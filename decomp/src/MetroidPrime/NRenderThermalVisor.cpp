#include "MetroidPrime/NRenderThermalVisor.hpp"

#include "Kyoto/CRandom16.hpp"
#include "Kyoto/CResourceFactory.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsTransformCache.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp" // skUnknownMaterialId
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Graphics/CRender2D.hpp"
#include "Kyoto/Graphics/CScalableRenderTargetTexture.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneRenderQuery.hpp"
#include "Kyoto/Graphics/SModelThermalParams.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/NMaterialBlur.hpp"
#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "Kyoto/Materials/NMaterialSimpleTexture.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CGameRenderCommandState.hpp"
#include "MetroidPrime/CModelRenderCommandsMP1.hpp"
#include "MetroidPrime/CSceneGameDataMP1.hpp"
#include "MetroidPrime/NRenderLooseData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderLooseDataMP1.hpp"

typedef rstl::ncrc_ptr< CGraphicsTextureToken > TTexture;
typedef TCachedToken< NMaterialInstance::CMaterialInstanceResource > TMaterialToken;

namespace NRenderThermalVisor {

namespace NMaterialThermalBlendPassCold {
EMaterialDataId get_static_texture_data_id() { return kMDI_TCH0; }
EMaterialDataId get_static_params_data_id() { return kMDI_CCH0; }
} // namespace NMaterialThermalBlendPassCold

namespace NMaterialThermalBlendPassHot {
EMaterialDataId get_cold_color_id() { return kMDI_CCH0; }
EMaterialDataId get_hot_params_data_id() { return kMDI_CCH1; }
} // namespace NMaterialThermalBlendPassHot

namespace NMaterialThermalBlendPassUpscale {
EMaterialDataId get_upscale_params_id() { return kMDI_CCH0; }
int get_inv_scan_line_interval_channel() { return 0; }
} // namespace NMaterialThermalBlendPassUpscale

namespace NMaterialModelThermalOverride {
EMaterialDataId get_clip_plane_id() { return kMDI_CLP0; }
} // namespace NMaterialModelThermalOverride

// The names of the fields are guesses.
class CData : public IData {
public:
  CData(TMaterialToken&& cold, TMaterialToken&& hot, TMaterialToken&& upscale, TMaterialToken&& modelOverride);
  ~CData() override;

  // The size, halved as often as the file says.
  inline uint Reduce(uint size) const { return rstl::max_val(size >> mSizeShift, 1u); }

  TMaterialToken mColdMaterial;
  TMaterialToken mHotMaterial;
  TMaterialToken mUpscaleMaterial;
  TMaterialToken mOverrideMaterial;
  rstl::single_ptr< CMaterialInstanceData > mColdParams;
  rstl::single_ptr< CMaterialInstanceData > mHotParams;
  rstl::single_ptr< CMaterialInstanceData > mUpscaleParams;
  rstl::single_ptr< CMaterialInstanceData > mLastFrameMaterial;
  rstl::single_ptr< CMaterialInstanceData > mBlurAcross;
  rstl::single_ptr< CMaterialInstanceData > mBlurDown;
  rstl::ncrc_ptr< CGraphicsFrameBufferToken > mFrameBuffer;
  rstl::ncrc_ptr< CGraphicsFrameBufferToken > mBlurFrameBuffer;
  rstl::reserved_vector< CScalableRenderTargetTexture, 2 > mColorTextures; // of this frame and the last
  CScalableRenderTargetTexture mDepthTexture;
  uint mSizeShift;
  uint mCurrentColor;
  float mTime; // since the visor came up
  float mColdScale;
  float mFullSizeTime; // drawn coarser before this
  float mLastFrameAlpha;
  NSceneRenderContext::TFlags mRenderFlags;
};
CHECK_SIZEOF(CData, 0x848);

const TTexture& get_thermal_noise_texture() {
  return CGraphicsUtilCache::Get()->GetNoiseTexture(CGraphicsUtilCache::ENoiseTextureType(4));
}

static inline CToken GetMaterial(const CObjectId& id) {
  return gpResourceStore->GetObj(NMaterialInstanceFormat::build_tag(id, CObjectId::Invalid()));
}

rstl::single_ptr< IData > create_render_data() {
  SLdrRenderLooseDataMP1 looseData;
  if (!NRenderLooseDataMP1::load_render_data(looseData, *gpResourceFactoryImpl, *gpResourceStore)) {
    return rstl::single_ptr< IData >();
  }
  const SLdrThermalVisorLooseData& thermal = looseData.mThermalVisorLooseData;
  if (thermal.x0_ == CObjectId::Invalid() || thermal.x10_ == CObjectId::Invalid() ||
      thermal.x20_ == CObjectId::Invalid() || thermal.x30_ == CObjectId::Invalid()) {
    return rstl::single_ptr< IData >();
  }

  TMaterialToken cold(GetMaterial(thermal.x0_));
  TMaterialToken hot(GetMaterial(thermal.x10_));
  TMaterialToken upscale(GetMaterial(thermal.x20_));
  TMaterialToken modelOverride(GetMaterial(thermal.x30_));
  CData* data = NEW CData(rstl::move(cold), rstl::move(hot), rstl::move(upscale), rstl::move(modelOverride));
  {
    CMaterialInstanceDataBuilder builder;
    builder.AddTextureRaw(NMaterialThermalBlendPassCold::get_static_texture_data_id(), get_thermal_noise_texture())
        .AddColor(NMaterialThermalBlendPassCold::get_static_params_data_id(), CColor4f(0.f, 0.f, 0.f, 0.f));
    data->mColdParams = builder.Finalize(skUnknownMaterialId, TMaterialFlags());
  }
  {
    CMaterialInstanceDataBuilder builder;
    builder.AddColor(NMaterialThermalBlendPassHot::get_hot_params_data_id(), CColor4f(0.f, 0.f, 0.f, 0.f));
    data->mHotParams = builder.Finalize(skUnknownMaterialId, TMaterialFlags());
  }
  {
    CMaterialInstanceDataBuilder builder;
    builder.AddColor(NMaterialThermalBlendPassUpscale::get_upscale_params_id(), CColor4f(0.f, 0.f, 0.f, 0.f));
    data->mUpscaleParams = builder.Finalize(skUnknownMaterialId, TMaterialFlags());
  }
  data->mLastFrameMaterial = NMaterialSimpleTexture::build_texture_sample_mod_color_untransformed_instance(
      TTexture(), CColor4f(1.f, 1.f, 1.f, thermal.x44_));
  const uint blur = thermal.x48_;
  if (blur >= 1 && blur <= 3) {
    const NMaterialBlur::EBlurKernelSize size = NMaterialBlur::EBlurKernelSize(blur - 1);
    data->mBlurAcross = NMaterialBlur::build_blur_instance(NMaterialBlur::EBlurPass(0), size,
                                                           NMaterialBlur::EBlurKernelWeight(0), TTexture());
    data->mBlurDown = NMaterialBlur::build_blur_instance(NMaterialBlur::EBlurPass(1), size,
                                                         NMaterialBlur::EBlurKernelWeight(0), TTexture());
  }
  data->mSizeShift = thermal.x4c_;
  data->mFullSizeTime = CMath::NeonMax(thermal.x40_, 0.001f);
  data->mLastFrameAlpha = thermal.x44_;
  data->mRenderFlags.Set(NSceneRenderContext::EFlag(9), thermal.x50_);
  data->mRenderFlags.Set(NSceneRenderContext::EFlag(10), thermal.x51_);
  data->mRenderFlags.Set(NSceneRenderContext::EFlag(11), thermal.x52_);
  data->mRenderFlags.Set(NSceneRenderContext::EFlag(12), thermal.x53_);
  data->mRenderFlags.Set(NSceneRenderContext::kF_ReadsColor, true);
  return rstl::single_ptr< IData >(data);
}

CData::CData(TMaterialToken&& cold, TMaterialToken&& hot, TMaterialToken&& upscale, TMaterialToken&& modelOverride)
: mColdMaterial(rstl::move(cold))
, mHotMaterial(rstl::move(hot))
, mUpscaleMaterial(rstl::move(upscale))
, mOverrideMaterial(rstl::move(modelOverride))
, mDepthTexture(SScalableTextureDesc::RenderTarget())
, mSizeShift(1)
, mCurrentColor(0)
, mTime(0.f)
, mColdScale(0.f)
, mFullSizeTime(0.15f)
, mLastFrameAlpha(0.5f) {
  mColdMaterial.Lock();
  mHotMaterial.Lock();
  mUpscaleMaterial.Lock();
  mOverrideMaterial.Lock();
  mColdMaterial.TryCache();
  mHotMaterial.TryCache();
  mUpscaleMaterial.TryCache();
  mOverrideMaterial.TryCache();
  mColorTextures.push_back(CScalableRenderTargetTexture(SScalableTextureDesc::RenderTarget()));
  mColorTextures.push_back(CScalableRenderTargetTexture(SScalableTextureDesc::RenderTarget()));
}

CData::~CData() {}

rstl::ncrc_ptr< CGraphicsFrameBufferToken > init_frame(const rstl::ncrc_ptr< CGraphicsFrameBufferToken >& target,
                                                       float time, float coldScale, IData& thermal) {
  CData& data = static_cast< CData& >(thermal);
  data.mColdScale = coldScale;
  data.mTime = time;
  const ETextureFormat colorFormat = target->GetColorAttachment(0)->GetFormat();
  const ETextureFormat depthFormat = target->GetDepthAttachment()->GetFormat();
  if (!data.mFrameBuffer) {
    const SScalableTextureDim maximum(data.Reduce(1600), data.Reduce(900), 1, 1);
    data.mColorTextures[0].InitializeMaximumTexture(maximum, colorFormat);
    data.mColorTextures[1].InitializeMaximumTexture(maximum, colorFormat);
    data.mDepthTexture.InitializeMaximumTexture(maximum, depthFormat);
    data.mFrameBuffer = CGraphicsUtil::BuildEmptyFrameBuffer();
    data.mBlurFrameBuffer = CGraphicsUtil::BuildEmptyFrameBuffer();
  }

  data.mCurrentColor ^= 1;
  uint width = data.Reduce(target->GetWidth());
  uint height = data.Reduce(target->GetHeight());
  if (data.mFullSizeTime > time) {
    // Six sizes, for the visor to come up.
    const float size = (__builtin_floorf(time * FastReciprocalF(data.mFullSizeTime) * 6.f) + 1.f) / 6.f;
    width = rstl::max_val(uint(size * float(width)), 1u);
    height = rstl::max_val(uint(size * float(height)), 1u);
  }
  TTexture color;
  TTexture depth;
  const SScalableTextureDim dim(width, height, 1, 1);
  data.mColorTextures[data.mCurrentColor].InitializeScaledTexture(dim, &color);
  data.mDepthTexture.InitializeScaledTexture(dim, &depth);
  data.mFrameBuffer->ReplaceAttachments(color, depth);
  return data.mFrameBuffer;
}

void init_render_context(CSceneRenderContext& renderContext, const IData& data) {
  NSceneRenderContext::TFlags& flags = renderContext.mBins.Flags();
  flags = NSceneRenderContext::TFlags(flags.GetBits() | static_cast< const CData& >(data).mRenderFlags.GetBits());
}

void init_render_query_for_cold_pass(CSceneRenderQuery& query) {
  CMeshDrawFilter filter = query.GetMeshDrawFilter();
  filter.AppendInclusion(EMeshFlag(22));
  filter.RemoveInclusion(EMeshFlag(19));
  query.SetMeshDrawFilter(filter);
}

void init_render_query_for_hot_pass(CSceneRenderQuery& query) {
  CMeshDrawFilter filter = query.GetMeshDrawFilter();
  filter.AppendInclusion(EMeshFlag(19));
  filter.RemoveInclusion(EMeshFlag(22));
  query.SetMeshDrawFilter(filter);
}

[[gnu::always_inline]] static inline CVector4f BuildThermalParams(float heat, float bias, float inverseExposure,
                                                                  const CData& data) {
  if (const NMaterialInstance::CMaterialInstanceResource* material = data.mOverrideMaterial.GetLast()) {
    if (const CColor4f* params = material->GetData()->GetColor(kMDI_HOTP)) {
      heat = params->GetRed() * heat;
      bias = params->GetRed() * bias + params->GetGreen();
    }
  }
  return CVector4f(heat * inverseExposure, bias * inverseExposure, 0.f, 0.f);
}

CVector4f build_thermal_params(float heat, float bias, float inverseExposure, const IData& data) {
  return BuildThermalParams(heat, bias, inverseExposure, static_cast< const CData& >(data));
}

CGraphicsState build_thermal_graphics_state(const CModelFlagsMPT& flags) {
  CGraphicsState state;
  if (flags.GetOtherFlags().Has(EModelFlagMPT(19))) {
    state.SetCullMode(kCM_Back);
  }
  return state;
}

void append_scene_thermal_mtrl_data(CMaterialInstance& instance, CMaterialInstance& fallback,
                                    SModelOverrideMtrlData& data, const SModelThermalParams& params,
                                    const CScene& scene, const CSceneRenderContext& renderContext) {
  if (const CSceneGameDataMP1* gameData =
          static_cast< const CSceneGameDataMP1* >(scene.GetSceneGameDataInterfacePtr())) {
    if (const IData* thermal = gameData->mThermalData) {
      const float inverseExposure = renderContext.mTonemapParams.GetInverseExposure(kEU_Auto);
      append_model_override_and_fallback_mtrl(instance, fallback, data, params.mHeat, params.mBias, inverseExposure,
                                              params.xc_, *thermal);
    }
  }
}

[[gnu::always_inline]] static inline void SetHeat(SModelOverrideMtrlData& data, float heat, float bias,
                                                  float inverseExposure, const CData& thermal) {
  if (!data.mHeat.valid()) {
    data.mHeat.emplace(skUnknownMaterialId, TMaterialFlags(),
                       CMaterialColorData(kMDI_HOTP, CColor4f::FromVector4f(
                                                         BuildThermalParams(heat, bias, inverseExposure, thermal))));
  }
}

[[gnu::always_inline]] static inline void SetClipPlane(SModelOverrideMtrlData& data, const CVector4f& clipPlane) {
  data.mClipPlane.emplace(
      skUnknownMaterialId, TMaterialFlags(),
      CMaterialColorData(NMaterialModelThermalOverride::get_clip_plane_id(), CColor4f::FromVector4f(clipPlane)));
}

[[gnu::weak]] void append_model_override_and_fallback_mtrl(CMaterialInstance& instance, CMaterialInstance& fallback,
                                                           SModelOverrideMtrlData& data, float heat, float bias,
                                                           float inverseExposure,
                                                           const rstl::optional_object< CVector4f >& clipPlane,
                                                           const IData& thermalData) {
  const CData& thermal = static_cast< const CData& >(thermalData);
  SetHeat(data, heat, bias, inverseExposure, thermal);
  instance.Append(&*data.mHeat);
  fallback.Append(&*data.mHeat);
  if (const NMaterialInstance::CMaterialInstanceResource* material = thermal.mOverrideMaterial.GetLast()) {
    fallback.Append(material->GetData());
  }
  if (clipPlane.valid()) {
    SetClipPlane(data, *clipPlane);
    instance.Append(&*data.mClipPlane);
    fallback.Append(&*data.mClipPlane);
  }
}

void append_model_fallback_mtrl(CMaterialInstance& fallback, SModelOverrideMtrlData& data, float heat, float bias,
                                float inverseExposure, const rstl::optional_object< CVector4f >& clipPlane,
                                const IData& thermalData) {
  const CData& thermal = static_cast< const CData& >(thermalData);
  SetHeat(data, heat, bias, inverseExposure, thermal);
  fallback.Append(&*data.mHeat);
  if (const NMaterialInstance::CMaterialInstanceResource* material = thermal.mOverrideMaterial.GetLast()) {
    fallback.Append(material->GetData());
  }
  if (clipPlane.valid()) {
    SetClipPlane(data, *clipPlane);
    fallback.Append(&*data.mClipPlane);
  }
}

void append_vfx_mtrl(CMaterialInstance& instance, SVFXOverrideMtrlData& data, float heat, float inverseExposure,
                     const IData& thermal) {
  if (!data.mColor.valid()) {
    data.mColor.emplace(skUnknownMaterialId, TMaterialFlags(), kMDI_PCMD, CColor4f(heat, heat, heat, 1.f));
  }
  if (!data.mHeat.valid()) {
    data.mHeat.emplace(
        skUnknownMaterialId, TMaterialFlags(),
        CMaterialColorData(kMDI_HOTP, CColor4f::FromVector4f(BuildThermalParams(
                                          heat, 0.f, inverseExposure, static_cast< const CData& >(thermal)))));
  }
  instance.Append(&*data.mColor);
  instance.Append(&*data.mHeat);
}

namespace {

// Puts the transforms back in the end. The name is a guess.
class CScopedTransforms {
public:
  inline explicit CScopedTransforms(CGraphicsTransformCache& transforms)
  : mTransforms(transforms)
  , mPrevious(transforms) {}
  inline ~CScopedTransforms() {
    mTransforms = mPrevious;
    mTransforms.MarkChanged();
  }

private:
  CGraphicsTransformCache& mTransforms;
  CGraphicsTransformCache mPrevious;
};

} // namespace

void thermal_blend_cold(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                        IData& thermal) {
  CData& data = static_cast< CData& >(thermal);
  if (!data.mColdMaterial.TryToCache() || !data.mColdMaterial.GetLast()->IsLoadedAndReady()) {
    return;
  }
  CGraphicsTransformCache& transforms = context.TransformCache();
  const CScopedTransforms scoped(transforms);
  if (CColor4f* params = data.mColdParams->Color(NMaterialThermalBlendPassCold::get_static_params_data_id())) {
    const CColor4f* fileParams =
        data.mColdMaterial.GetLast()->GetData()->GetColor(NMaterialThermalBlendPassCold::get_static_params_data_id());
    const float amount = fileParams != nullptr ? fileParams->GetRed() : 0.f;
    const TTexture& noise = get_thermal_noise_texture();
    const CVector2i viewport = context.GetBoundFrameBuffer()->GetViewportDimensions();
    static CRandom16 sRandom('TRML');
    const float repeat = float(uint(viewport.GetX()) / noise->GetWidth());
    const float offsetX = sRandom.RangeF(0.f, 1.f);
    const float offsetY = sRandom.RangeF(0.f, 1.f);
    *params = CColor4f(amount, repeat, offsetX, offsetY);
  }
  CMaterialInstance material;
  material.Append(renderContext.mMaterialInstance);
  material.Append(data.mColdParams.get());
  material.Append(data.mColdMaterial.GetLast()->GetData());
  CRender2D::SetupTransforms(transforms);
  CRender2D::BindState(context, kBM_Opaque);
  CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly_Untransformed(context, material);
}

void thermal_blend_hot(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                       IData& thermal) {
  CData& data = static_cast< CData& >(thermal);
  if (!data.mHotMaterial.TryToCache() || !data.mHotMaterial.GetLast()->IsLoadedAndReady()) {
    return;
  }
  CGraphicsTransformCache& transforms = context.TransformCache();
  const CScopedTransforms scoped(transforms);
  CRender2D::SetupTransforms(transforms);
  CRender2D::BindState(context, kBM_Opaque);
  if (CColor4f* params = data.mHotParams->Color(NMaterialThermalBlendPassHot::get_hot_params_data_id())) {
    params->SetRed(data.mColdScale);
  }
  CMaterialInstance material;
  material.Append(renderContext.mMaterialInstance);
  material.Append(data.mHotParams.get());
  material.Append(data.mHotMaterial.GetLast()->GetData());
  CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly_Untransformed(context, material);
  context.InsertBarrier(kBT_WaitFor1);

  if (data.mBlurAcross.get() != nullptr && data.mBlurDown.get() != nullptr) {
    CGraphicsFrameBufferToken& bound = *context.GetBoundFrameBuffer();
    data.mBlurFrameBuffer->ReplaceAttachments(renderContext.mBuffers.mColorCopy, TTexture());
    context.BindFrameBuffer(*data.mBlurFrameBuffer);
    data.mBlurAcross->BindTextureData(NMaterialBlur::get_blur_texture_data_id(), bound.GetColorAttachment(0));
    CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly_Untransformed(context, *data.mBlurAcross);
    context.InsertBarrier(kBT_WaitFor1);
    data.mBlurAcross->BindTextureData(NMaterialBlur::get_blur_texture_data_id(), TTexture());
    data.mBlurFrameBuffer->ClearAttachments();
    context.BindFrameBuffer(bound);
    data.mBlurDown->BindTextureData(NMaterialBlur::get_blur_texture_data_id(), renderContext.mBuffers.mColorCopy);
    CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly_Untransformed(context, *data.mBlurDown);
    data.mBlurDown->BindTextureData(NMaterialBlur::get_blur_texture_data_id(), TTexture());
  }

  if (data.mLastFrameAlpha > 0.f && data.mTime > 0.1f) {
    data.mLastFrameMaterial->BindTextureData(NMaterialSimpleTexture::get_texture_sample_data_id(),
                                             data.mColorTextures[data.mCurrentColor ^ 1].GetLastTexture());
    CRender2D::BindState(context, kBM_Alpha);
    CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly_Untransformed(context, *data.mLastFrameMaterial);
    data.mLastFrameMaterial->BindTextureData(NMaterialSimpleTexture::get_texture_sample_data_id(), TTexture());
  }
}

void thermal_blend_upscale(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                           IData& thermal) {
  CData& data = static_cast< CData& >(thermal);
  if (!data.mUpscaleMaterial.TryToCache() || !data.mUpscaleMaterial.GetLast()->IsLoadedAndReady()) {
    return;
  }
  CGraphicsTransformCache& transforms = context.TransformCache();
  const CScopedTransforms scoped(transforms);
  if (CColor4f* params = data.mUpscaleParams->Color(NMaterialThermalBlendPassUpscale::get_upscale_params_id())) {
    const CColor4f* fileParams =
        data.mUpscaleMaterial.GetLast()->GetData()->GetColor(NMaterialThermalBlendPassUpscale::get_upscale_params_id());
    const CColor4f values = fileParams != nullptr ? *fileParams : CColor4f(1.f, 0.f, 0.f, 0.f);
    // The lines of the picture are as far apart on every screen.
    const float interval =
        float(uint(context.GetBoundFrameBuffer()->GetWidth())) / 1600.f * FastReciprocalF(values.GetRed());
    *params = CColor4f(FastReciprocalF(CMath::NeonMax(interval, 0.001f)), values.GetGreen(), values.GetBlue(),
                       values.GetAlpha());
  }
  CMaterialInstance material;
  material.Append(renderContext.mMaterialInstance);
  material.Append(data.mUpscaleParams.get());
  material.Append(data.mUpscaleMaterial.GetLast()->GetData());
  CRender2D::SetupTransforms(transforms);
  CRender2D::BindState(context, kBM_Opaque);
  CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly_Untransformed(context, material);
}

void queue_render_thermal_instances(CGameRenderCommandState& state, TInstances&& instances,
                                    const SModelThermalParams& params, const CModelFlagsMPT& flags) {
  state.AddUnsortedThermalCommand< NCustomRender::CThermalInstancesModelRenderCommandMP1 >(rstl::move(instances),
                                                                                           params, flags);
  for (const rstl::rc_ptr< ISceneNodeHandle >& node : instances) {
    state.AddDepthSortedThermalCommand< NCustomRender::CThermalModelRenderCommandMP1 >(node, params, flags);
  }
}

} // namespace NRenderThermalVisor
