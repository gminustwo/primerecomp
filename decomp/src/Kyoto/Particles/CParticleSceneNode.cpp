#include "Kyoto/Particles/CParticleSceneNode.hpp"

#include "Kyoto/Graphics/CBakedLightingManager.hpp"
#include "Kyoto/Graphics/CDrawState.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsIndexBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/CCameraSceneNode.hpp"
#include "Kyoto/Graphics/CModelRenderable.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CScopedDrawState.hpp"
#include "Kyoto/Graphics/CSceneRenderBins.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneRenderQuery.hpp"
#include "Kyoto/Graphics/CSceneRenderSort.hpp"
#include "Kyoto/Graphics/CScopedGraphicsDepthBias.hpp"
#include "Kyoto/Graphics/NDepthFx.hpp"
#include "Kyoto/Graphics/NHardwareOcclusion.hpp"
#include "Kyoto/Graphics/NRenderUtil.hpp"
#include "Kyoto/Graphics/NVariableRateShading.hpp"
#include "Kyoto/Graphics/STextureUsageInfo.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Materials/NMaterialFormat.hpp"
#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "Kyoto/Materials/NMaterialParticle.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CModelParticleDataManager.hpp"
#include "Kyoto/Particles/CParticleDescription.hpp"
#include "Kyoto/Particles/CParticleStaticRenderState.hpp"
#include "Kyoto/Particles/CSwooshDescription.hpp"
#include "rstl/memory_array.hpp"

// UpdateRenderData_* and what they use are in files of their own.

typedef CParticleStaticRenderState TStatic;

CParticleSceneNode::CParticleSceneNode(CScene& scene, TNodeId id, const CParticleSceneNodeCreateData& createData,
                                       const rstl::ncrc_ptr< CParticleSceneNodeData >& data)
: CRenderSceneNode(id, createData.mBase, data)
, mDescription(*createData.mDescription)
, mParticleDrawFlags(data->mDrawFlags)
, mTransform(CTransform4f::skIdentity)
, mInstanceStride(0)
, mInstanceSize(0)
, mVertexInputMapping(-1)
, mDrawCount(0)
, mVisibilityQuery(createData.mVisibilityQuery)
, mVisibility(1.f)
, mUsesGroupNode(createData.mFlags.Has(NParticleSceneNode::ECreateFlag(0)))
, mDescriptionToken(createData.mDescription)
, mTransformValue(nullptr)
, mColorValue(nullptr)
, mColorValue2(nullptr)
, mAlphaSliceValue(nullptr)
, mSoftnessValue(nullptr)
, mMaterial(nullptr)
, mMaterialInstance(nullptr)
, mReady(false) {
  if (data) {
    mState = data->mState;
  }
  if (mState.get() == nullptr) {
    mState.assign(new CParticleDynamicRenderState());
  }
  const CParticleStaticRenderState& state = GetStaticState();
  const int kind = state.GetMeshKind();
  mFlags.Set(kF_Unsorted, mFlags.Has(kF_Unsorted) || kind == 0 || state.GetFlags().Has(TStatic::kF_Unknown13));
  const bool custom = GetHasOverrideCustomMaterial();
  if (kind == 0) {
    if (int(state.GetModelAssets().size()) > 0) {
      BuildModelParticleManager(scene, state);
    }
  } else if (!custom) {
    if (const TLockedToken< CMaterial >* material = state.GetMaterial()) {
      mMaterial = reinterpret_cast< const NMaterialFormat::CMaterialResourceToken* >(**material);
    }
    BuildParticleMaterialInstance(*mDescription, state, mMaterialData, mFlags);
    if (mMaterialData.get() != nullptr) {
      CacheMaterialDataPointers(*mMaterialData);
    }
    mReady = true;
  }
}

bool CParticleSceneNode::GetHasOverrideCustomMaterial() const {
  const CParticleStaticRenderState& state = GetStaticState();
  return state.GetMaterialInstanceResourceToken() != nullptr && state.HasCustomMaterial();
}

void CParticleSceneNode::BuildModelParticleManager(CScene& scene, const CParticleStaticRenderState& state) {
  mModels.reset(new ("NA", nullptr) NParticleSceneNode::CModelParticleDataManager(scene, *this, state));
}

// The picture that colors it can move in the alpha channel of the other one, or of several in one.
static inline bool uses_alpha_texture(const CParticleStaticRenderState& state) {
  return state.GetAlphaTexture().valid() && state.GetFlags().Has(TStatic::kF_HasAlphaTexture);
}

bool CParticleSceneNode::BuildParticleMaterialInstance(const CParticleDescription& description,
                                                       const CParticleStaticRenderState& state,
                                                       rstl::single_ptr< CMaterialInstanceData >& data,
                                                       TFlags& flags) {
  const TStatic::TFlags stateFlags = state.GetFlags();
  const bool hasDiffuse = state.GetDiffuseTexture().valid();
  const bool usesAlpha = uses_alpha_texture(state);
  const bool hasSlices = (hasDiffuse && stateFlags.Has(TStatic::kF_DiffuseTextureIsArray)) |
                         (usesAlpha && stateFlags.Has(TStatic::kF_AlphaTextureIsArray));
  const bool hasAlphaOfItsOwn = description.HasAlphaTexture();
  const bool needsSlice = hasSlices | description.HasAlphaArrayTexture();
  const bool thresholds = description.GetAnimatedThresholdingDescriptionPtr() != nullptr;
  const bool indexesColors = description.GetColorIndexingDescriptionPtr() != nullptr;
  const bool indexesOpacity = description.GetOpacityIndexingDescriptionPtr() != nullptr;
  bool fadesNearThings = false;
  if (description.mType == NParticle::kPT_Element) {
    fadesNearThings = static_cast< const CGenDescription& >(description).mParticle.mRender.x94_.mHasId;
  } else if (description.mType == NParticle::kPT_Swoosh) {
    fadesNearThings = static_cast< const CSwooshDescription& >(description).mSoftFadeVar.mHasId;
  }

  CMaterialInstanceDataBuilder builder;
  int control = 0;
  if (uses_alpha_texture(state) && state.GetFlags().Has(TStatic::kF_Unknown4)) {
    control |= 1;
  }
  if (state.GetFlags().Has(TStatic::kF_Unknown1)) {
    control |= 2;
  }
  if (description.GetOpacityErosionAdditionalVariableAddress().mHasId) {
    control |= 4;
  }
  builder.AddInt(kMDI_PFLG, control);
  if (needsSlice) {
    builder.AddColor(kMDI_PTAI, CColor4f(0.f, 0.f, 0.f, 1.f));
  }
  uchar added = 0;
  if (hasDiffuse) {
    uint coord = 0;
    const ETextureWrap wrap = ETextureWrap(description.GetDiffuseTextureWrapMode());
    builder.AddTextureToken(kMDI_DIFT, *state.GetDiffuseTexture(),
                            STextureUsageInfo(coord++, kTF_None, wrap, kTB_None));
    if (usesAlpha) {
      builder.AddTextureToken(kMDI_INDI, *state.GetAlphaTexture(),
                              STextureUsageInfo(coord++, kTF_None, wrap, kTB_None));
      added |= 1 << kF_ReadsColor;
    }
    if (hasAlphaOfItsOwn) {
      const ETextureWrap alphaWrap = ETextureWrap(description.GetAlphaTextureWrapMode());
      builder.AddTextureToken(kMDI_OPCT, *description.GetAlphaTextureToken(),
                              STextureUsageInfo(coord++, kTF_None, alphaWrap, kTB_None));
    }
    if (fadesNearThings) {
      builder.AddFloat(kMDI_PZSO, 0.f);
      added |= 1 << kF_ReadsDepth;
    }
    if (thresholds) {
      const ETextureWrap thresholdWrap = ETextureWrap(description.GetThresholdTextureWrapMode());
      builder.AddTextureToken(kMDI_OTMP, *description.GetThresholdTextureToken(),
                              STextureUsageInfo(coord++, kTF_None, thresholdWrap, kTB_None));
      builder.AddFloat(kMDI_OTHS, 0.f);
    }
    if (indexesColors) {
      const ETextureWrap gradientWrap = ETextureWrap(description.GetColorGradientTextureWrapMode());
      builder.AddTextureToken(kMDI_CGMP, *description.GetColorGradientTextureToken(),
                              STextureUsageInfo(coord++, kTF_None, gradientWrap, kTB_None));
    }
    if (indexesOpacity) {
      const ETextureWrap gradientWrap = ETextureWrap(description.GetOpacityGradientTextureWrapMode());
      builder.AddTextureToken(kMDI_OGMP, *description.GetOpacityGradientTextureToken(),
                              STextureUsageInfo(coord++, kTF_None, gradientWrap, kTB_None));
    }
  }

  const SMaterialFunctionDesc* function;
  if (state.GetMeshKind() == 1) {
    builder.AddColor(kMDI_PSXT, CColor4f::FromVector4f(state.GetSpriteExtents()));
    if (stateFlags.Has(TStatic::kF_RotatesOrStretches)) {
      function = &NMaterialParticle::get_vecsprite_function_desc();
      builder.AddColor(kMDI_PVLO, CColor4f(0.f, 0.f, 0.f, 1.f));
    } else {
      function = &NMaterialParticle::get_sprite_function_desc();
      builder.AddMatrix4(kMDI_PXFM, CMatrix4f::skIdentity);
    }
  } else if (state.GetMeshKind() == 2) {
    function = &NMaterialParticle::get_quad_function_desc();
  } else {
    function = &NMaterialParticle::get_swoosh_function_desc();
  }
  if (function->mTypeId == skInvalidMaterialId) {
    data.reset();
    return false;
  }
  data = builder.Finalize(function->mTypeId, TMaterialFlags());
  flags = TFlags(uchar(flags.GetBits() | added));
  return true;
}

void CParticleSceneNode::CacheMaterialDataPointers(CMaterialInstanceData& data) {
  mTransformValue = data.Matrix4(kMDI_PXFM);
  mColorValue = data.Color(kMDI_PVLO);
  mColorValue2 = data.Color(kMDI_PTAI);
  mAlphaSliceValue = data.Scalar(kMDI_PZSO);
  mSoftnessValue = data.Scalar(kMDI_OTHS);
}

CParticleSceneNode::~CParticleSceneNode() {}

void CParticleSceneNode::PullTransferData(CScene& scene) {
  CRenderSceneNode::PullTransferData(scene);
  if (mActive) {
    CParticleSceneNodeData& data = static_cast< CParticleSceneNodeData& >(*mData);
    mParticleDrawFlags = data.mDrawFlags;
    if (data.mState.get() != nullptr) {
      mState.take(data.mState);
    }
    data.mVisibility = mVisibility;
  }
}

void CParticleSceneNode::PreRenderDataForScene(CScene& scene) {
  const CParticleStaticRenderState& state = GetStaticState();
  mReady = UpdateModelReadyToRender(scene, state);
  mReady &= UpdateCustomMaterialReadyToRender(state);
}

bool CParticleSceneNode::UpdateModelReadyToRender(CScene& scene, const CParticleStaticRenderState& state) {
  if (state.GetMeshKind() == 0 && mModels.get() != nullptr) {
    mModels->UpdateModelReadiness(*this, scene);
    if (!mModels->IsReady()) {
      return false;
    }
  }
  return true;
}

bool CParticleSceneNode::UpdateCustomMaterialReadyToRender(const CParticleStaticRenderState& state) {
  const TToken< NMaterialInstance::CMaterialInstanceResource >* token = state.GetMaterialInstanceResourceToken();
  if (token == nullptr || mMaterialInstance != nullptr) {
    return true;
  }
  if (!token->HasLoaded()) {
    return false;
  }
  TLockedToken< NMaterialInstance::CMaterialInstanceResource > locked(*token);
  const NMaterialInstance::CMaterialInstanceResource* resource = *locked;
  if (!resource->IsLoadedAndReady()) {
    return false;
  }
  mMaterialInstance = resource;
  mMaterial = &resource->GetMaterialResource();
  BuildParticleMaterialInstanceCustom(state, *mMaterialInstance, mMaterialData, mFlags);
  if (mMaterialData.get() != nullptr) {
    CacheMaterialDataPointers(*mMaterialData);
  }
  return true;
}

void CParticleSceneNode::PreRenderDataForFirstVisible(const CScene& scene) {
  if (mModels.get() != nullptr) {
    mModels->PreRenderDataForFirstVisible(scene);
  }
}

void CParticleSceneNode::PreRenderDataForContext(const CScene& scene, CGraphicsDeviceContext& context,
                                                 const CSceneRenderContext& renderContext, CSceneRenderBins& bins) {
  UpdateRenderDataForContext(scene, context, renderContext, nullptr);
  if (mVisibilityQuery.valid()) {
    UpdateOcclusionQueries(renderContext, *mVisibilityQuery, bins);
  }
  if (mModels.get() != nullptr) {
    mModels->PreRenderDataForContext(scene, renderContext, bins);
  }
  if (mFlags.Has(kF_ReadsColor)) {
    bins.Flags().Set(NSceneRenderContext::kF_ReadsColor, true);
  }
  if (mFlags.Has(kF_ReadsDepth)) {
    bins.Flags().Set(NSceneRenderContext::kF_ReadsDepth, true);
  }
}

void CParticleSceneNode::UpdateRenderDataForContext(const CScene& scene, CGraphicsDeviceContext& context,
                                                    const CSceneRenderContext& renderContext,
                                                    CGraphicsDebugDraw* debugDraw) {
  mDrawCount = 0;
  const CParticleStaticRenderState& state = GetStaticState();
  if (mAlphaSliceValue != nullptr) {
    *mAlphaSliceValue = mState->xdc_;
  }
  if (mSoftnessValue != nullptr) {
    *mSoftnessValue = mState->mSoftness;
  }
  const SUpdateRenderDataContext update = {
      context, scene, renderContext, NParticleSceneNode::resolve_inverse_exposure(*this, renderContext.mTonemapParams),
      debugDraw};
  switch (state.GetMeshKind()) {
  case 0:
    if (mModels.get() != nullptr && mModels->IsReady() && mState->mModelCount > 0) {
      UpdateRenderDataModels(update);
    }
    break;
  case 1:
    UpdateRenderData_Sprite(update);
    break;
  case 2:
    UpdateRenderData_PlanarSquareModel(update);
    break;
  case 3:
    UpdateRenderData_Swoosh(update);
    break;
  case 4:
    UpdateRenderData_Electric2(update);
    break;
  }
}

void CParticleSceneNode::UpdateRenderDataModels(const SUpdateRenderDataContext& context) {
  const NParticle::ESortMode mode = NParticle::ESortMode(mDescription->GetSortMode());
  if (mode != NParticle::kSM_None && mode != NParticle::kSM_ParticleOrder) {
    CVector3f direction;
    if (mode == NParticle::kSM_Depth) {
      if (GetStaticState().GetFlags().Has(TStatic::kF_Unknown5)) {
        direction = mState->mGlobalOffset;
      } else {
        const CTransform4f& camera = context.mScene.GetDrawCamera()->GetCameraToWorld();
        const CTransform4f effect = mState->GetCoords().BuildTransform();
        CTransform4f toCamera;
        CTransform4f::GetInverse(&toCamera, camera);
        const CTransform4f view = toCamera * effect;
        direction = CVector3f(view.Get(2, 0), view.Get(2, 1), view.Get(2, 2));
      }
    }
    mModels->SortParticles(mState->GetModels(), direction, mode);
  }
  if (mModels->GetRenderMethod() != NParticleSceneNode::kRM_Single) {
    mModels->BuildInstanceData(context.mContext);
  }
  if (mDescription->GetAnimatedThresholdingDescriptionPtr() != nullptr) {
    mModels->UpdateOpacityThresholdingUniformData(*mState);
  }
}

// How much of it can be seen: what nothing hides, of everything.
void CParticleSceneNode::UpdateOcclusionQueries(const CSceneRenderContext& renderContext,
                                                const NParticleSceneNode::CVisibilityQueryDesc& desc,
                                                CSceneRenderBins& bins) {
  const NHardwareOcclusion::CQueryStore* store = renderContext.mOcclusionQueries;
  if (store == nullptr) {
    return;
  }
  const NHardwareOcclusion::TContextId visibleId = {ulong(mId.GetRaw()) << 32};
  const NHardwareOcclusion::TContextId allId = {ulong(mId.GetRaw()) << 32 | 1};
  const rstl::optional_object< ulong, true > visible = store->GetLatestResult(visibleId);
  const rstl::optional_object< ulong, true > all = store->GetLatestResult(allId);
  if (visible.valid() && all.valid()) {
    mVisibility = *all != 0 ? float(double(*visible) / double(*all)) : 0.f;
  }
  const CVector3f center = mState->mEmitterTranslation;
  const CVector2f size(desc.x0_, desc.x4_);
  bins.AddHardwareOcclusionQuery(NHardwareOcclusion::SQueryInfo(
      center, size, visibleId, NHardwareOcclusion::TQueryFlags(1 << NHardwareOcclusion::kQF_DepthTest)));
  bins.AddHardwareOcclusionQuery(
      NHardwareOcclusion::SQueryInfo(center, size, allId, NHardwareOcclusion::TQueryFlags()));
}

void CParticleSceneNode::ConstructDepthBias(CGraphicsDeviceContext& context,
                                            rstl::optional_object< CScopedGraphicsDepthBias >& bias) const {
  const float distance = mState->mUpdateTimeOffset;
  if (distance != 0.f) {
    CVector2f range(0.f, 1.f);
    if (mDescription->x6b_2_) {
      range = *context.GetDepthRanges();
    }
    const CGraphicsTransformCache& transforms = context.TransformCache();
    bias.emplace(context, CScopedGraphicsDepthBias::CalculateProjMatrixDepthBias(
                              GetBounds().GetCenterPoint(), distance, transforms.GetRetroViewToWorld(),
                              transforms.GetViewToClip(), range));
  }
}

void CParticleSceneNode::BindGraphicsState(CGraphicsDeviceContext& context, const CParticleStaticRenderState& state,
                                           const CParticleDrawParams& params) const {
  CGraphicsState graphics;
  const TStatic::TFlags flags = state.GetFlags();
  graphics.SetDepthMode(SDepthModeState(kDTE_Enabled,
                                        flags.Has(TStatic::kF_Unknown7) ? ECompareFunction(4) : ECompareFunction(1),
                                        EDepthWriteEnabled(flags.Has(TStatic::kF_Unknown6))));
  if (params.mBlendMode != EBlendMode(-1)) {
    graphics.SetBlendMode(SBlendModeState(params.mBlendMode));
  } else {
    SBlendModeState blend = state.GetBlendState();
    const int own = GetMaterialInstanceBlendMode();
    if (own != -1) {
      blend = SBlendModeState(EBlendMode(own));
    }
    graphics.SetBlendMode(blend);
  }
  context.BindState(graphics);
}

int CParticleSceneNode::GetMaterialInstanceBlendMode() const {
  return mMaterialInstance != nullptr ? int(mMaterialInstance->GetBlendMode()) : -1;
}

void CParticleSceneNode::AppendBakedLightingIfRequested(const CSceneRenderContext& renderContext,
                                                        CMaterialInstance& instance) const {
  if (GetUseBakedLightingProbes()) {
    if (const CBakedLightingManager* lighting = renderContext.mBakedLighting) {
      instance.Append(lighting->GetBakedLightingProbeTextureMtrl());
      instance.Append(lighting->GetModulationColor());
    }
  }
}

bool CParticleSceneNode::GetUseBakedLightingProbes() const {
  return GetStaticState().GetFlags().Has(TStatic::kF_Unknown14) || (mModels.get() != nullptr && mModels->AllowsBakedLightProbes());
}

void CParticleSceneNode::AppendCustomMaterialData(CMaterialInstance& instance) const {
  if (mState->mCustomMaterial.get() != nullptr) {
    instance.Append(mState->mCustomMaterial->mSystemVars.get());
  }
  if (mMaterialInstance != nullptr) {
    instance.Append(mMaterialInstance->GetData());
  }
}

const NMaterialInstance::CMaterialInstanceResource* CParticleSceneNode::GetMaterialInstanceResourceToken() const {
  return mMaterialInstance;
}

// What flat particles draw with, without what lights them unless they aren't sorted.
static inline void remove_light_data(TMaterialDataMask& mask, bool dynamicLights) {
  TMaterialDataMask lights;
  lights.Set(kMDI_SHDD);
  lights.Set(kMDI_LIT);
  if (dynamicLights) {
    lights.Set(kMDI_ALLD);
    lights.Set(kMDI_DLLD);
    lights.Set(kMDI_CLLD);
  }
  mask.Remove(lights);
}

void CParticleSceneNode::RenderSpriteEntries(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                             const CParticleDrawParams& params, CMaterialInstance& instance) const {
  if (mMaterial == nullptr || mMaterialData.get() == nullptr || !mMaterialData->IsReady() || mDrawCount == 0) {
    return;
  }
  BindGraphicsState(context, GetStaticState(), params);
  CScopedCullMode cullMode(context, kCM_None);
  context.TransformCache().BindModelToWorld(mTransform);
  if (mFlags.Has(kF_ReadsDepth)) {
    context.TransformCache().BindCustom0(NRenderUtil::BuildDepthAdjustedInverseProjectionMatrix(context));
  }
  instance.Append(mMaterialData.get());
  if (!GetStaticState().GetFlags().Has(TStatic::kF_Fogged)) {
    NDepthFx::inject_volumetric_depth_fx_data(renderContext, GetBounds(), instance);
    NDepthFx::inject_analytic_depth_fx_data(renderContext, instance);
  }
  AppendBakedLightingIfRequested(renderContext, instance);
  AppendCustomMaterialData(instance);

  EMaterialTechnique technique = renderContext.mTechnique;
  EMaterialTechnique otherTechnique = renderContext.mFallbackTechnique;
  if (mMaterialInstance != nullptr) {
    technique = EMaterialTechnique(renderContext.x9ac_);
    otherTechnique = kMT_ParticleTechniqueSprite;
  }
  TMaterialDataMask mask;
  mask.SetAll();
  if (!mFlags.Has(kF_Unsorted)) {
    remove_light_data(mask, true);
  }
  const CMaterialInstance masked = instance.MakeMaskedView(mask, TMaterialFlags(~0u));

  const SParticleBufferInfo& shape =
      CGraphicsUtilCache::Get()->GetParticleBuffers(GetParticleGenDesc()->mParticle.mSprite.x3c_);
  const CGraphicsVertexBufferToken* const vertices = shape.mVertexBuffer.get();
  SVertexBufferBindLayout buffers;
  const CGraphicsBufferToken* const instances = NParticleGfxMem::buffer_for_alloc(mVertices);
  buffers.mBuffers[0] =
      SVertexBufferBindDesc(vertices, vertices->GetInputMapId(), 0, vertices->GetBufferStride(0));
  buffers.mBuffers[1] = SVertexBufferBindDesc(instances, TVertexInputMappingID(mVertexInputMapping), mVertices.mOffset,
                                              mInstanceStride);
  CMaterialExec::DrawIndexedInstancedMeshWithResource(context, buffers, *shape.mIndexBuffer, masked, *mMaterial,
                                                      shape.mPrimitive, 0, shape.mIndexCount, 0, mDrawCount, technique,
                                                      otherTechnique);
}

const CGenDescription* CParticleSceneNode::GetParticleGenDesc() const {
  return static_cast< const CGenDescription* >(mDescription);
}

void CParticleSceneNode::RenderModelEntries(NParticleSceneNode::ERenderPass pass, CGraphicsDeviceContext& context,
                                            const CSceneRenderContext& renderContext,
                                            const CParticleDrawParams& params, CMaterialInstance& instance) const {
  if (mModels->IsReady() && mState->mModelCount > 0) {
    AppendBakedLightingIfRequested(renderContext, instance);
    instance.Append(mMaterialData.get());
    AppendCustomMaterialData(instance);
    if (mFlags.Has(kF_ReadsDepth)) {
      context.TransformCache().BindCustom0(NRenderUtil::BuildDepthAdjustedInverseProjectionMatrix(context));
    }
    mModels->Render(pass, *mState, context, renderContext, instance, params, GetBounds());
  }
}

void CParticleSceneNode::RenderSwooshEntries(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                                             const CParticleDrawParams& params, CMaterialInstance& instance) const {
  if (mMaterial == nullptr || mMaterialData.get() == nullptr || !mMaterialData->IsReady() || !mIndexBuffer ||
      mVertexInputMapping == -1 || mDrawCount == 0) {
    return;
  }
  BindGraphicsState(context, GetStaticState(), params);
  CScopedCullMode cullMode(context, kCM_None);
  context.TransformCache().BindModelToWorld(mTransform);
  if (mFlags.Has(kF_ReadsDepth)) {
    context.TransformCache().BindCustom0(NRenderUtil::BuildDepthAdjustedInverseProjectionMatrix(context));
  }
  instance.Append(mMaterialData.get());
  if (!GetStaticState().GetFlags().Has(TStatic::kF_Fogged)) {
    NDepthFx::inject_volumetric_depth_fx_data(renderContext, GetBounds(), instance);
    NDepthFx::inject_analytic_depth_fx_data(renderContext, instance);
  }
  AppendBakedLightingIfRequested(renderContext, instance);
  AppendCustomMaterialData(instance);

  EMaterialTechnique technique = renderContext.mTechnique;
  EMaterialTechnique otherTechnique = renderContext.mFallbackTechnique;
  if (mMaterialInstance != nullptr) {
    technique = EMaterialTechnique(renderContext.x9b0_);
    otherTechnique = kMT_ParticleTechniqueSwoosh;
  }
  TMaterialDataMask mask;
  mask.SetAll();
  if (!mFlags.Has(kF_Unsorted)) {
    remove_light_data(mask, false);
  }
  const CMaterialInstance masked = instance.MakeMaskedView(mask, TMaterialFlags(~0u));

  SVertexBufferBindLayout buffers;
  buffers.mBuffers[0] =
      SVertexBufferBindDesc(NParticleGfxMem::buffer_for_alloc(mVertices), TVertexInputMappingID(mVertexInputMapping),
                            mVertices.mOffset, mInstanceStride);
  CMaterialExec::DrawIndexedMeshWithResource(context, buffers, *mIndexBuffer, masked, *mMaterial, kPrim_Triangles, 0,
                                             mDrawCount, technique, otherTechnique);
}

bool CParticleSceneNode::GetUsesGroupNode() const { return mUsesGroupNode; }

bool CParticleSceneNode::GenerateInstanceBuffer(CGraphicsVertexComponentCollector&& components, uint count) {
  components.MarkInstanced(1);
  components.Finalize();
  mInstanceStride = components.GetBufferStride(0);
  mInstanceSize = mInstanceStride * count;
  mVertexInputMapping = components.ComputeVertexInputMappingID();
  return true;
}

bool CParticleSceneNode::UpdateContiguousRibbonIndexBuffer(CGraphicsDeviceContext& context, uint quads) {
  const rstl::ncrc_ptr< CGraphicsIndexBufferToken > shared =
      CGraphicsUtilCache::Get()->GetParticleRibbonIndexBuffer(quads);
  if (shared) {
    mIndexBuffer = shared;
    return true;
  }
  CGraphicsUtil::ExpandIndexBufferIfRequired(mOwnIndexBuffer, CGraphicsIndexBufferToken::EDataType(1), quads * 6);
  CScopedGraphicsIndexBufferLocker lock(context, *mOwnIndexBuffer, CGraphicsIndexBufferToken::ELockType(1), nullptr);
  ushort* indices = static_cast< ushort* >(lock.GetData());
  if (indices == nullptr) {
    return false;
  }
  for (uint i = 0; i < quads; ++i) {
    const uint first = i * 4;
    indices[0] = ushort(first);
    indices[1] = ushort(first | 2);
    indices[2] = ushort(first | 1);
    indices[3] = ushort(first);
    indices[4] = ushort(first | 3);
    indices[5] = ushort(first | 2);
    indices += 6;
  }
  mIndexBuffer = mOwnIndexBuffer;
  return true;
}

bool CParticleSceneNode::UpdateSwooshIndexBuffer(const SSwooshIndexBufferParameters& params, uint count,
                                                 rstl::memory_array< uint > breaks) {
  mIndexBuffer = CGraphicsUtilCache::Get()->GetParticleSwooshIndexBuffer(params, count, breaks);
  return bool(mIndexBuffer);
}

void CParticleSceneNode::BuildParticleMaterialInstanceCustom(
    const CParticleStaticRenderState& state, const NMaterialInstance::CMaterialInstanceResource& resource,
    rstl::single_ptr< CMaterialInstanceData >& data, TFlags& flags) {
  CMaterialInstanceDataBuilder builder;
  builder.AddColor(kMDI_PCMD, CColor4f(1.f, 1.f, 1.f, 1.f));
  bool usesTraits = true;
  switch (state.GetMeshKind()) {
  case 0:
  case 3:
  case 4:
    break;
  case 1: {
    const bool turns = state.GetFlags().Has(TStatic::kF_RotatesOrStretches);
    const EMaterialDataId orientation = NMaterialParticle::get_particle_orientation_data_id();
    if (turns) {
      builder.AddInt(orientation, NMaterialParticle::kPO_GPU_VectorOrientedSprite);
      builder.AddColor(kMDI_PVLO, CColor4f(0.f, 0.f, 0.f, 1.f));
    } else {
      builder.AddInt(orientation, NMaterialParticle::kPO_GPU_Sprite);
      builder.AddMatrix4(kMDI_PXFM, CMatrix4f::skIdentity);
    }
    builder.AddColor(kMDI_PSXT, CColor4f::FromVector4f(state.GetSpriteExtents()));
    break;
  }
  case 2:
    builder.AddInt(NMaterialParticle::get_particle_orientation_data_id(), NMaterialParticle::kPO_CPU);
    builder.AddColor(kMDI_PSXT, CColor4f::FromVector4f(state.GetSpriteExtents()));
    break;
  default:
    usesTraits = false;
    break;
  }
  uchar added = 0;
  if (usesTraits) {
    const NMaterialInstance::TTraits traits = resource.GetTraits();
    added = traits.GetBits();
    if (traits.Has(NMaterialInstance::kT_3)) {
      builder.AddFloat(kMDI_PZSO, 0.f);
      added |= 1 << kF_ReadsDepth;
    }
    added &= 1 << kF_ReadsColor | 1 << kF_ReadsDepth;
  }
  data = builder.Finalize(skUnknownMaterialId, TMaterialFlags());
  flags = TFlags(uchar(flags.GetBits() | added));
}

void CParticleSceneNode::ProcessRenderQuery(const CSceneRenderQuery& query, CSceneRenderQueryResult& result) {
  if (mActive && CheckNodePassesQuery(query, mParticleDrawFlags, GetBounds())) {
    result.Add(this);
  }
}

void CParticleSceneNode::Simulate(CScene& scene, float dt) {
  CRenderSceneNode::Simulate(scene, dt);
  if (GetStaticState().GetMeshKind() == 0 && mModels.get() != nullptr) {
    mModels->Simulate(dt);
  }
}

void CParticleSceneNode::PreRenderForScene(CScene& scene) {
  CRenderSceneNode::PreRenderForScene(scene);
  PreRenderDataForScene(scene);
}

void CParticleSceneNode::PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                       const CSceneRenderContext& renderContext,
                                                       CSceneRenderBins& bins) {
  CRenderSceneNode::PreRenderForContextConcurrent(scene, context, renderContext, bins);
  x31_2_ = CheckNodePassesQuery(*renderContext.mQuery, GetBounds());
  if (!x31_2_) {
    return;
  }
  if (!mPreRendered) {
    mPreRendered = true;
    PreRenderDataForFirstVisible(scene);
  }
  PreRenderDataForContext(scene, context, renderContext, bins);

  const TStatic::TFlags flags = GetStaticState().GetFlags();
  if (flags.Has(TStatic::kF_Unsorted)) {
    if (mFlags.Has(kF_Unsorted)) {
      bins.Sort(kSRS_Unsorted).AddSortEntry(SSceneRenderSortEntry(this, GetBounds()));
    } else {
      bins.Sort(kSRS_Sorted).AddSortEntry(SSceneRenderSortEntry(this, 1, 0.f, GetBounds()));
    }
  }
  if (flags.Has(TStatic::kF_DepthSorted)) {
    const bool delayed =
        renderContext.mBins.GetFlags().Has(NSceneRenderContext::EFlag(5)) && flags.Has(TStatic::kF_Unknown18);
    CSceneRenderSort& sort = bins.Sort(delayed ? kSRS_DelayedSorted : kSRS_Sorted);
    const NSceneRenderSort::ESortType previous = sort.GetSortType();
    sort.SetSortType(NSceneRenderSort::ESortType(mDescription->mWaterSortMode));
    sort.AddSortEntry(SSceneRenderSortEntry(this, 2, mDescription->mSortBias, GetBounds()));
    sort.SetSortType(previous);
  }
}

void CParticleSceneNode::RenderUnsortedEntry(const CScene&, CGraphicsDeviceContext& context,
                                             CSceneRenderContext& renderContext, const SSceneRenderSortEntry&) const {
  Render(NParticleSceneNode::kRP_Unsorted, context, renderContext, CParticleDrawParams());
}

void CParticleSceneNode::Render(NParticleSceneNode::ERenderPass pass, CGraphicsDeviceContext& context,
                                CSceneRenderContext& renderContext, const CParticleDrawParams& params) const {
  if (!mReady) {
    return;
  }
  const CParticleStaticRenderState& state = GetStaticState();
  const TStatic::TFlags flags = state.GetFlags();
  const int kind = state.GetMeshKind();
  if (pass == NParticleSceneNode::kRP_Sorted) {
    if (!flags.Has(TStatic::kF_DepthSorted)) {
      return;
    }
  } else if (pass == NParticleSceneNode::kRP_Unsorted && !flags.Has(TStatic::kF_Unsorted)) {
    return;
  }
  if (renderContext.mTechnique == kMT_DepthOnly && state.GetMaterialInstanceResourceToken() != nullptr &&
      state.HasCustomMaterial()) {
    return;
  }
  NVariableRateShading::CScopedShadingMode shading(
      context, NVariableRateShading::EShadingMode(GetStaticState().GetShadingRate()));
  rstl::optional_object< CScopedGraphicsDepthBias > bias;
  ConstructDepthBias(context, bias);
  CMaterialInstance instance;
  instance.Append(renderContext.mMaterialInstance);
  switch (kind) {
  case 1:
  case 2:
    RenderSpriteEntries(context, renderContext, params, instance);
    break;
  case 3:
  case 4:
    RenderSwooshEntries(context, renderContext, params, instance);
    break;
  case 0:
    RenderModelEntries(pass, context, renderContext, params, instance);
    break;
  }
}

void CParticleSceneNode::RenderDepthSortedEntry(const CScene&, CGraphicsDeviceContext& context,
                                                CSceneRenderContext& renderContext,
                                                const SSceneRenderSortEntry& entry) const {
  Render((entry.mData & 1) != 0 ? NParticleSceneNode::kRP_Unsorted : NParticleSceneNode::kRP_Sorted, context,
         renderContext, CParticleDrawParams());
}

const CAABox& CParticleSceneNode::GetBounds() const { return mState->mBounds; }

const CTransform4f& CParticleSceneNode::GetTransform() const { return mTransform; }

const NMaterialFormat::CMaterialResourceToken* CParticleSceneNode::GetMaterialResourceToken() const {
  return mMaterial;
}
