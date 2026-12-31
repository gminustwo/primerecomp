#include "Kyoto/Graphics/CRenderPass_Tonemap.hpp"

#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CColorGradeData.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Graphics/CRender2D.hpp"
#include "Kyoto/Graphics/CScopedRasterizerDiscard.hpp"
#include "Kyoto/Graphics/NColorAccessibilityProduction.hpp"
#include "Kyoto/Graphics/NRenderColorAccessibility.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"
#include "Kyoto/Graphics/STonemapParams.hpp"
#include "Kyoto/Graphics/TextureUtil.hpp"
#include "Kyoto/Materials/CMaterial.hpp"
#include "Kyoto/Materials/CMaterialColorData.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/CMaterialTextureTokenData.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Materials/NMaterialBlend3D.hpp"
#include "Kyoto/Materials/NMaterialTonemap.hpp"
#include "Kyoto/Materials/SMaterialDrawInfo.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"
#include "Kyoto/Materials/TPODMaterialData.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Math/CVector4i.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"

typedef rstl::ncrc_ptr< CGraphicsTextureToken > TTexture;
typedef TPODMaterialData< NMaterialBlend3D::SBlendParams > TBlendParamsData;
typedef rstl::optional_object< TMaterialInstanceData_TypedSingle< CMaterialTextureTokenData > > TOptionalLut;

CRenderPass_Tonemap::CRenderPass_Tonemap()
: mMaterial(NMaterialTonemap::build_piecewise_filmic_instance(
      rstl::enum_bit_field< NMaterialTonemap::EFeatureFlag, int, NMaterialTonemap::EFeatureFlag(1) >(),
      NTonemap::build_tonemap_eval_params(STonemapParams::BuildLinear(0.0f)), TTexture()))
, mHeatmapMaterial(CMaterialInstanceDataBuilder()
                       .AddColor(NMaterialTonemap::get_heatmap_params_data_id0(), CColor4f(0.0f, 0.0f, 0.0f, 0.0f))
                       .AddColor(NMaterialTonemap::get_heatmap_params_data_id1(), CColor4f(0.0f, 0.0f, 0.0f, 0.0f))
                       .Finalize(NMaterialTonemap::get_function_desc().mTypeId, TMaterialFlags()))
, mFlags(mMaterial->Int(NMaterialTonemap::get_flags_data_id()))
, mExposureParams(mMaterial->Color(NMaterialTonemap::get_exposure_params_data_id()))
, mToeCurveParams(mMaterial->Color(NMaterialTonemap::get_toe_curve_params_data_id()))
, mMidLineParams(mMaterial->Color(NMaterialTonemap::get_mid_line_params_data_id()))
, mShoulderCurveParams(mMaterial->Color(NMaterialTonemap::get_shoulder_curve_params_data_id()))
, mHeatmapParams0(mHeatmapMaterial->Color(NMaterialTonemap::get_heatmap_params_data_id0()))
, mHeatmapParams1(mHeatmapMaterial->Color(NMaterialTonemap::get_heatmap_params_data_id1()))
, mSource(mMaterial->TextureRawData(NMaterialTonemap::get_source_texture_data_id())) {}

CRenderPass_Tonemap::~CRenderPass_Tonemap() {}

// The size of a color in the table, to look up between the middles of the first and the last.
static inline float GetLutTexelSize(const CGraphicsTextureToken& lut) {
  return FastReciprocalF(float(lut.GetWidth()));
}

void CRenderPass_Tonemap::Render(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                                 const TTexture& source, const STonemapParams& params,
                                 const CColorGradeData& colorGrade) {
  CRender2D::BindState(context, EBlendMode(0));
  BindMaterialData(context, params, source);
  CMaterialInstance material;
  material.Append(mMaterial.get());

  TOptionalLut colorBlindLut;
  CVector4f gradeParams = CVector4f::skZeroVector;
  bool hasLut = false;
  if (NRenderColorAccessibility::is_color_blind_render_active() &&
      NColorAccessibilityProduction::is_color_blind_lut_valid()) {
    const TCachedToken< CGraphicsTextureToken > lut = NColorAccessibilityProduction::get_color_blind_LUT();
    colorBlindLut.emplace(skUnknownMaterialId, TMaterialFlags(),
                          NMaterialTonemap::get_color_accessibility_lut_data_id(), lut);
    material.Append(&*colorBlindLut);
    const float texel = GetLutTexelSize(*lut.GetLast());
    gradeParams = CVector4f(gradeParams.GetX(), gradeParams.GetY(), texel * 0.5f, 1.0f - texel);
    hasLut = true;
  }

  TOptionalLut colorGradeLut;
  rstl::optional_object< TMaterialInstanceData_TypedSingle< CMaterialTextureRawData > > blendedLut;
  rstl::optional_object< TMaterialInstanceData_TypedSingle< CMaterialColorData > > gradeParamsData;
  if (colorGrade.IsValid() && NRenderDebugDefaults::skTonemap_AllowColorGrading) {
    if (colorGrade.GetLuts().size() > 1) {
      if (!BuildBlendedColorLut(context, colorGrade)) {
        return;
      }
      blendedLut.emplace(skUnknownMaterialId, TMaterialFlags(), NMaterialTonemap::get_color_grade_lut_data_id(),
                         mBlendedLut);
      material.Append(&*blendedLut);
    } else {
      colorGradeLut.emplace(skUnknownMaterialId, TMaterialFlags(), NMaterialTonemap::get_color_grade_lut_data_id(),
                            TCachedToken< CGraphicsTextureToken >(*colorGrade.GetLuts()[0].mLut));
      material.Append(&*colorGradeLut);
    }
    const TLockedToken< CGraphicsTextureToken > lut(*colorGrade.GetLuts()[0].mLut);
    const float texel = GetLutTexelSize(**lut);
    gradeParams = CVector4f(texel * 0.5f, 1.0f - texel, gradeParams.GetZ(), gradeParams.GetW());
    hasLut = true;
  }
  if (hasLut) {
    gradeParamsData.emplace(skUnknownMaterialId, TMaterialFlags(), NMaterialTonemap::get_color_grade_params_data_id(),
                            CColor4f::FromVector4f(gradeParams));
    material.Append(&*gradeParamsData);
  }
  CRender2D::DrawFullTarget_Untransformed(context, target, material);
  mSource->SetTexture(TTexture());
}

void CRenderPass_Tonemap::BindMaterialData(CGraphicsDeviceContext& context, const STonemapParams& params,
                                           const TTexture& source) {
  const STonemapEvalParams eval = NTonemap::build_tonemap_eval_params(params);
  *mFlags = NRenderDebugDefaults::skTonemap_DebugView;
  *mExposureParams = CColor4f::FromVector4f(eval.mExposures);
  *mToeCurveParams = CColor4f::FromVector4f(eval.mToeCurve);
  *mMidLineParams = CColor4f::FromVector4f(eval.mMidLine);
  *mShoulderCurveParams = CColor4f::FromVector4f(eval.mShoulderCurve);
  mSource->SetTexture(source);
}

bool CRenderPass_Tonemap::BuildBlendedColorLut(CGraphicsDeviceContext& context, const CColorGradeData& colorGrade) {
  const rstl::reserved_vector< SColorGradeLutEntry, 4 >& luts = colorGrade.GetLuts();
  const TLockedToken< CGraphicsTextureToken > first(*luts[0].mLut);
  if (mBlendedLut.get() == nullptr ||
      !NTextureUtil::size_and_format_match_3D(*mBlendedLut, first->GetFormat(), first->GetWidth(), first->GetHeight(),
                                              first->GetDepthRange().mCount)) {
    mBlendedLut = CGraphicsUtil::BuildTexture(SBuildTextureParams(
        kTT_3D, first->GetFormat(), first->GetMultiSample(), first->GetWidth(), first->GetHeight(),
        first->GetDepthRange().mCount, first->GetMipLevelRange().mCount, 0x11, 0,
        first->GetDefaultSampler()->GetParams()));
    if (mBlendedLut.get() == nullptr) {
      return false;
    }
  }
  if (mBlendMaterial.get() == nullptr) {
    CMaterialInstanceDataBuilder builder;
    builder.AddTextureRaw(NMaterialBlend3D::get_output_texture_data_id(), TTexture())
        .EmplaceComplexData< TBlendParamsData >(
            NMaterialBlend3D::get_blend_params_data_id(),
            NMaterialBlend3D::SBlendParams{CVector4f::skZeroVector, CVector4i::skZeroVector});
    mBlendMaterial = builder.Finalize(NMaterialBlend3D::get_function_desc().mTypeId, TMaterialFlags());
  }

  static const EMaterialDataId skInputIds[] = {
      NMaterialBlend3D::get_input_texture_0_data_id(), NMaterialBlend3D::get_input_texture_1_data_id(),
      NMaterialBlend3D::get_input_texture_2_data_id(), NMaterialBlend3D::get_input_texture_3_data_id()};
  CMaterialInstance material;
  rstl::reserved_vector< TOptionalLut, 4 > inputs;
  material.Append(mBlendMaterial.get());
  TBlendParamsData* const params = static_cast< TBlendParamsData* >(
      mBlendMaterial->ComplexData(NMaterialBlend3D::get_blend_params_data_id()));
  if (params == nullptr) {
    return false;
  }
  params->Get().mSize = CVector4i(first->GetWidth(), first->GetHeight(), 0, 0);
  params->Get().mWeights = CVector4f::skZeroVector;
  float* const weights = reinterpret_cast< float* >(&params->Get().mWeights);
  mBlendMaterial->BindTextureData(NMaterialBlend3D::get_output_texture_data_id(), mBlendedLut);
  inputs.resize(luts.size(), TOptionalLut());
  for (int i = 0; i < luts.size(); ++i) {
    inputs[i].emplace(skUnknownMaterialId, TMaterialFlags(), skInputIds[i],
                      TCachedToken< CGraphicsTextureToken >(*luts[i].mLut));
    weights[i] = luts[i].mWeight;
    material.Append(&*inputs[i]);
  }

  // The vertex shader does it, once for each color.
  const CScopedRasterizerDiscard discard(context);
  context.ClearBoundVertexBuffer();
  SMaterialDrawInfo info(kMT_Invalid, kMP_Invalid, nullptr, 0, 0);
  if (const CMaterial* applied = CMaterialExec::ApplyMaterial(context, material, info)) {
    context.DrawPrimitives(EPrimitive(0), 0,
                           mBlendedLut->GetWidth() * mBlendedLut->GetHeight() * mBlendedLut->GetDepthRange().mCount);
    context.InsertBarrier(kBT_WaitFor1);
    applied->DetachMaterial(context, info);
  }
  return true;
}

void CRenderPass_Tonemap::DisplayHeatmap(CGraphicsDeviceContext& context) {}
