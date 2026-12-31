#include "Kyoto/Graphics/CFogVolumeSceneNode.hpp"
#include "Kyoto/Math/CMath.hpp"

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CCameraSceneNode.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Graphics/CModelRenderState.hpp"
#include "Kyoto/Graphics/CModelRenderUtil.hpp"
#include "Kyoto/Graphics/CModelRenderableDrawContext.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneRenderBins.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneRenderQuery.hpp"
#include "Kyoto/Graphics/CSceneRenderSort.hpp"
#include "Kyoto/Graphics/NDepthFx.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/Graphics/NTextureLUT.hpp"
#include "Kyoto/Graphics/STextureUsageInfo.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/CDepthFxMaterialData.hpp"
#include "Kyoto/Materials/CFogVolumeMaterialData.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/CMaterialTextureRawData.hpp"
#include "Kyoto/Materials/NMaterialFogParams.hpp"
#include "Kyoto/Materials/NMaterialFogVolume.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "rstl/optional_object.hpp"

typedef TSceneNodeMsg1< NSceneNode::kM_0, SFogDensitySplineBlendParams, 'DENS' > TBlendDensitySplineMsg;

static const uint skRampWidth = 128;

static inline float get_inverse_depth(float depth) { return FastReciprocalF(CMath::NeonMax(depth, 0.001f)); }

// The name is a guess.
[[gnu::noinline]] static rstl::single_ptr< CMaterialInstanceData >
build_depth_fx_material(float maxTime, float intensity, const rstl::ncrc_ptr< CGraphicsTextureToken >& densityRamp) {
  CMaterialInstanceDataBuilder builder;
  builder.EmplaceComplexData< CDepthFxNodeMaterialData >(maxTime, intensity, densityRamp);
  return builder.Finalize(skUnknownMaterialId, TMaterialFlags());
}

// How much of the fog there is by the angle one looks at the surface: what the cosine is multiplied with, and before
// that what is added. The name is a guess.
static inline CColor4f get_fresnel_params(float start, float end) {
  if (__builtin_fabsf(start - end) < 1.e-5f) {
    end += 0.001f;
  }
  const float range = start - end;
  return CColor4f(-end / range, 1.f / range, 0.f, 0.f);
}

CFogVolumeSceneNode::CFogVolumeSceneNode(CScene& scene, TNodeId id, const CFogVolumeSceneNodeCreateData& createData,
                                         const rstl::ncrc_ptr< CFogVolumeSceneNodeData >& data)
: CRenderSceneNode(id, createData.mBase, data)
, mBounds(CAABox::skInvertedBox)
, mRenderable(CTransform4f::skIdentity, *createData.mStore, createData.mModel, createData.mArea)
, mDepthTextureData(nullptr)
, mVolumeData(nullptr)
, mDensityRamp(NTextureLUT::build_1D_R8_UNORM_texture_for_spline(createData.mDensity, skRampWidth,
                                                                  NTextureLUT::TFlags(1)))
, mTextureVelocity(createData.mTextureVelocity)
, mTime(0.f)
, mRenderOnce(createData.mFlags.Has(CFogVolumeSceneNodeCreateData::kVF_Unknown3))
, mDirty(true)
, mUniversalBounds(createData.mFlags.Has(CFogVolumeSceneNodeCreateData::kVF_Unknown4))
, mRenderTargetsLostId(0) {
  typedef CFogVolumeSceneNodeCreateData TCreateData;
  const float maxTime = createData.mDensity.GetMaxTime();
  const CColor4f color = CColor4f::ScaleRGB(createData.mColor, createData.mColorIntensity);
  rstl::optional_object< CColor4f > fresnel;
  if (createData.mFlags.Has(TCreateData::kVF_Fresnel)) {
    fresnel = get_fresnel_params(createData.mFresnelStart, createData.mFresnelEnd);
  }
  {
    CMaterialInstanceDataBuilder builder;
    builder.AddFloat(kMDI_RCH0, FastReciprocalF(maxTime))
        .AddTextureRaw(kMDI_FOGR, mDensityRamp)
        .AddTextureRaw(kMDI_ZBUF, rstl::ncrc_ptr< CGraphicsTextureToken >())
        .AddColor(kMDI_CCH1, color);
    if (createData.mTexture != gkInvalidAssetId) {
      const CToken texture =
          createData.mStore->GetObj(NTextureFormat::build_texture_tag(createData.mTexture, createData.mArea));
      const STextureUsageInfo usage(0, ETextureFilter(-1), ETextureWrap(createData.mFlags.Has(TCreateData::kVF_TileX)),
                                    ETextureWrap(createData.mFlags.Has(TCreateData::kVF_TileY)),
                                    ETextureWrap(createData.mFlags.Has(TCreateData::kVF_TileZ)), ETextureBorder(-1));
      rstl::single_ptr< CMaterialData > volumeData(new ("NA", nullptr) CFogVolumeMaterialData(
          kMDI_XCH0, texture, usage, createData.mTextureScale, CVector3f::skZeroVector));
      builder.AddComplexData(rstl::move(volumeData));
    }
    if (fresnel.valid()) {
      builder.AddColor(kMDI_CCH2, *fresnel);
    }
    mMaterial = builder.Finalize(NMaterialFogVolume::get_function_desc().mTypeId, TMaterialFlags());
    mDepthTextureData = mMaterial->TextureRawData(kMDI_ZBUF);
    mVolumeData = static_cast< CFogVolumeMaterialData* >(mMaterial->ComplexData(kMDI_XCH0));
  }
  mFogParams = NMaterialFogParams::build_fog_params_fog_volume_instance(
      createData.mFlags.Has(TCreateData::kVF_Fresnel) ? NMaterialFogParams::kFPSM_FogVolume_Fresnel
                                                      : NMaterialFogParams::kFPSM_FogVolume);
  {
    CMaterialInstanceDataBuilder builder;
    builder.AddColor(kMDI_CCH1, createData.mColor);
    if (fresnel.valid()) {
      builder.AddColor(kMDI_CCH2, *fresnel);
    }
    mFogColors = builder.Finalize(skUnknownMaterialId, TMaterialFlags());
  }
  mDepthFxMaterial = build_depth_fx_material(maxTime, createData.mColorIntensity, mDensityRamp);
  mAdditiveDepthFxMaterial = build_depth_fx_material(maxTime, 0.f, mDensityRamp);
  mRenderable.UpdateModelReadiness(scene, nullptr);
}

CFogVolumeSceneNode::~CFogVolumeSceneNode() {}

CSceneNodeMsg CFogVolumeSceneNode::BuildBlendDensitySplineMsg(const SFogDensitySplineBlendParams& params) {
  return TBlendDensitySplineMsg::Build(params);
}

void CFogVolumeSceneNode::HandleMsg(CScene&, const CSceneNodeMsg& msg) {
  switch (msg.GetMsg()) {
  case NSceneNode::kM_0:
    UpdateDensitySplineFromBlend(CGraphicsServerDevice::DefaultContext(), TBlendDensitySplineMsg::Get(msg));
    break;
  default:
    break;
  }
}

bool CFogVolumeSceneNode::UpdateDensitySplineFromBlend(CGraphicsDeviceContext& context,
                                                       const SFogDensitySplineBlendParams& params) {
  const CScopedGraphicsTextureMapper mapper(context, *mDensityRamp, CGraphicsTextureToken::EMapType(1));
  if (mapper.GetMapping().mData == nullptr) {
    return false;
  }
  rstl::memory_array< uchar > texels(static_cast< uchar* >(mapper.GetMapping().mData), int(mDensityRamp->GetWidth()));
  if (!NTextureLUT::update_1D_R8_UNORM_texture_for_spline_blend(texels, params.mFrom, params.mTo, params.mBlend)) {
    return false;
  }
  const float from = params.mFrom.GetMaxTime();
  const float to = params.mTo.GetMaxTime();
  const float blend = params.mBlend;
  float* const inverseDepth = mMaterial->Scalar(kMDI_RCH0);
  CDepthFxNodeMaterialData* const depthFx =
      static_cast< CDepthFxNodeMaterialData* >(mDepthFxMaterial->ComplexData(kMDI_DFXN));
  CDepthFxNodeMaterialData* const additiveDepthFx =
      static_cast< CDepthFxNodeMaterialData* >(mAdditiveDepthFxMaterial->ComplexData(kMDI_DFXN));
  if (inverseDepth == nullptr || depthFx == nullptr || additiveDepthFx == nullptr) {
    return false;
  }
  const float value = get_inverse_depth(from + (to - from) * blend);
  *inverseDepth = value;
  depthFx->SetInverseDepth(value);
  additiveDepthFx->SetInverseDepth(value);
  return true;
}

void CFogVolumeSceneNode::PullTransferData(CScene& scene) {
  CRenderSceneNode::PullTransferData(scene);
  if (!mActive) {
    return;
  }
  const CFogVolumeSceneNodeData& data = static_cast< const CFogVolumeSceneNodeData& >(*mData);
  mRenderable.SetTransform(data.mTransform);
  if (const CColor4f* const color = mMaterial->GetColor(kMDI_CCH1)) {
    *const_cast< CColor4f* >(color) = data.mFogColor;
  }
}

void CFogVolumeSceneNode::ProcessRenderQuery(const CSceneRenderQuery& query, CSceneRenderQueryResult& result) {
  CRenderSceneNode::ProcessRenderQuery(query, result);
}

void CFogVolumeSceneNode::Simulate(CScene& scene, float dt) {
  CRenderSceneNode::Simulate(scene, dt);
  if (mVolumeData != nullptr) {
    mTime += dt;
    mVolumeData->SetDensityOffset(mTextureVelocity * mTime);
  }
  mRenderable.Simulate(dt);
}

void CFogVolumeSceneNode::PreRenderForScene(CScene& scene) {
  CRenderSceneNode::PreRenderForScene(scene);
  mRenderable.UpdateModelReadiness(scene, nullptr);
  if (mRenderable.IsReady()) {
    mBounds = mRenderable.GetBounds();
  }
}

void CFogVolumeSceneNode::PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                        const CSceneRenderContext& renderContext,
                                                        CSceneRenderBins& bins) {
  CRenderSceneNode::PreRenderForContextConcurrent(scene, context, renderContext, bins);
  x31_2_ = CheckNodePassesQuery(*renderContext.mQuery, mRenderable);
  if (!x31_2_) {
    return;
  }
  if (!mPreRendered) {
    mPreRendered = true;
    mRenderable.PreRenderForFirstVisible(scene);
  }
  UpdateDirtyStatusAndContextFlags(bins);
  mRenderable.PreRenderForContext(scene, renderContext, bins);
  if (renderContext.mBins.GetFlags().Has(NSceneRenderContext::EFlag(9))) {
    return;
  }
  const CAABox bounds = mRenderable.GetBounds();
  bins.Sort(kSRS_DepthFxSorted).AddSortEntry(SSceneRenderSortEntry(this, bounds));
  const CCameraSceneNode* const camera = scene.GetDrawCamera();
  const CAABox depthFxBounds = mUniversalBounds ? NDepthFx::make_universal_bounds()
                                                : NDepthFx::extrude_volume_bounds(bounds, camera->GetCameraToWorld());
  bins.AddDepthFxNodeData(NDepthFx::SDepthFxData(NDepthFx::kDFT_Volumetric, 2, depthFxBounds, *mDepthFxMaterial,
                                                 *mAdditiveDepthFxMaterial));
}

void CFogVolumeSceneNode::UpdateDirtyStatusAndContextFlags(CSceneRenderBins& bins) {
  bins.Flags().Set(NSceneRenderContext::kF_0, true);
  bins.Flags().Set(NSceneRenderContext::kF_ReadsDepthFx, true);
  const uint lostId = CGraphicsServerDevice::GetRenderTargetsLostId();
  if (lostId != mRenderTargetsLostId) {
    mRenderTargetsLostId = lostId;
    mDirty = true;
  }
  if (mDirty) {
    bins.Flags().Set(NSceneRenderContext::kF_RedrawDepthFx, true);
    if (mRenderOnce && mRenderable.IsReady()) {
      mDirty = false;
    }
  }
}

void CFogVolumeSceneNode::RenderDepthSortedEntry(const CScene& scene, CGraphicsDeviceContext& context,
                                                 CSceneRenderContext& renderContext,
                                                 const SSceneRenderSortEntry&) const {
  if (mVolumeData != nullptr) {
    CTransform4f worldToView;
    CGraphicsMath::CreateNativeWorldToView(scene.GetDrawCamera()->GetCameraToWorld(), worldToView);
    const CTransform4f viewToModel = (worldToView * mRenderable.GetTransform()).GetInverse();
    mVolumeData->SetViewToModel(CMatrix4f(viewToModel));
  }
  const CMaterialInstance* const passInstance = renderContext.mMaterialInstance;
  const TMaterialHandle material = passInstance != nullptr ? passInstance->GetMaterialHandle() : kInvalidMaterialHandle;
  if (CMaterialExec::MaterialHandleIsOfValue(material, {NMaterialFogParams::get_function_desc().mTypeId})) {
    CMaterialInstance instance;
    instance.Append(passInstance);
    instance.Append(mFogParams.get());
    instance.Append(mFogColors.get());
    const CModelRenderState state;
    const CModelRenderableDrawContext drawContext(&renderContext, &instance, renderContext.mFallbackMaterialInstance,
                                                  &state, nullptr, nullptr, 1, 0);
    mRenderable.RenderAllNoState(context, drawContext, 0);
    return;
  }
  const rstl::ncrc_ptr< CGraphicsTextureToken > depth(renderContext.mBuffers.x30_);
  if (depth.get() == nullptr || !mMaterial->IsReady()) {
    return;
  }
  mDepthTextureData->SetTexture(depth);
  CModelRenderUtil::BindTransparentMeshState(context, ECompareFunction(4));
  CMaterialInstance instance;
  instance.Append(mMaterial.get());
  const CModelRenderState state;
  const CModelRenderableDrawContext drawContext(&renderContext, &instance, renderContext.mFallbackMaterialInstance,
                                                &state, nullptr, nullptr, 1, 0);
  mRenderable.RenderAllNoState(context, drawContext, 0);
  mDepthTextureData->SetTexture(rstl::ncrc_ptr< CGraphicsTextureToken >());
}

const CAABox& CFogVolumeSceneNode::GetBounds() const { return mBounds; }

const CTransform4f& CFogVolumeSceneNode::GetTransform() const { return mRenderable.GetTransform(); }
