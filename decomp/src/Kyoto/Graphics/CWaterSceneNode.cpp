#include "Kyoto/Graphics/CWaterSceneNode.hpp"

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CStoreManager.hpp"
#include "Kyoto/Graphics/CBakedLightingManager.hpp"
#include "Kyoto/Graphics/CCameraSceneNode.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CModelRenderState.hpp"
#include "Kyoto/Graphics/CModelRenderUtil.hpp"
#include "Kyoto/Graphics/CModelRenderableDrawContext.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneRenderBins.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneRenderSort.hpp"
#include "Kyoto/Graphics/CScopedDrawState.hpp"
#include "Kyoto/Graphics/NDepthFx.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/Graphics/STextureUsageInfo.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/CMaterialColorData.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/CMaterialIntData.hpp"
#include "Kyoto/Materials/CMaterialTextureRawData.hpp"
#include "Kyoto/Materials/CMaterialTextureTokenData.hpp"
#include "Kyoto/Materials/NMaterialFogParams.hpp"
#include "Kyoto/Materials/NMaterialWater.hpp"
#include "Kyoto/Materials/TPODMaterialData.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"

typedef TSceneNodeMsg1< NSceneNode::kM_0, SFlowMapUpdateData, 'FLOW' > TUpdateFlowTextureMsg;

// One of its textures can be replaced.
class CWaterSceneNode::CWaterMaterialInstanceData : public CMaterialInstanceData_Sorted {
public:
  inline CWaterMaterialInstanceData(const CGuid& type, TMaterialFlags flags, const TMaterialData& data)
  : CMaterialInstanceData_Sorted(type, flags, data) {}

  // The data is ours from now on.
  inline void ReplaceSourceFlowMap(CMaterialData* data) {
    for (CMaterialData*& old : mData) {
      if (old->GetId() == NMaterialWater::get_source_flow_map_id()) {
        delete old;
        old = data;
        return;
      }
    }
    delete data;
  }
};

static inline float AtLeast(float v, float min) { return v < min ? min : v; }

static inline CPlane TransformPlane(const CPlane& plane, const CTransform4f& xf) {
  const CTransform4f inverse = xf.GetInverse();
  const CVector3f point = xf * (plane.GetConstant() * plane.GetNormal());
  const CUnitVector3f normal(inverse.TransposeRotate(plane.GetNormal()));
  return CPlane(normal, CVector3f::Dot(point, normal));
}

static CMaterialTextureTokenData* AddTextureToken(rstl::vector< CMaterialData* >& data, EMaterialDataId id,
                                                  IObjectStore* store, const CObjectId& texture,
                                                  const CObjectId& requester, const STextureUsageInfo& usage) {
  if (texture == gkInvalidAssetId) {
    return nullptr;
  }
  const CToken token = store->GetObj(NTextureFormat::build_texture_tag(texture, requester));
  CMaterialTextureTokenData* tokenData =
      NEW CMaterialTextureTokenData(id, TCachedToken< CGraphicsTextureToken >(token), usage);
  data.push_back(tokenData);
  return tokenData;
}

CWaterSurfaceData::CWaterSurfaceData() : mNormalMapScale(1.f), mParams(nullptr) {}

void CWaterSurfaceData::SetTime(float time) { mParams->mTime = time; }

void CWaterSurfaceData::SetWaterSurfaceDimensions(const CVector2f& size) {
  mParams->mNormalMapRepeats = mNormalMapScale * (size.GetY() < size.GetX() ? size.GetX() : size.GetY());
}

void CWaterSurfaceData::SetViewspaceWaterPlane(const CVector4f& plane) { mParams->mViewspacePlane = plane; }

CWaterWaveSim::CWaterWaveSim() : mParams(nullptr) {
  mSpeeds[0] = 1.f;
  mSpeeds[1] = 1.f;
}

void CWaterWaveSim::SetTime(float time) {
  if (mParams != nullptr) {
    mParams->mWaves[0].mPhase = mSpeeds[0] * time;
    mParams->mWaves[1].mPhase = mSpeeds[1] * time;
  }
}

SWaterTransitionData::SWaterTransitionData(float strength, const SFlowMapUpdateData& update)
: mTime(0.f), mStartStrength(strength), mUpdate(update) {}

static inline ECullMode ChooseCullMode(CWaterSceneNodeCreateData::TFeatureFlags features) {
  typedef CWaterSceneNodeCreateData TData;
  if (!features.Has(TData::kFF_Surface)) {
    return kCM_Back;
  }
  if (features.Has(TData::kFF_CullFront) && features.Has(TData::kFF_CullBack)) {
    return kCM_None;
  }
  return !features.Has(TData::kFF_CullFront) && features.Has(TData::kFF_CullBack) ? kCM_Front : kCM_Back;
}

CWaterSceneNode::CWaterSceneNode(CScene& scene, TNodeId id, const CWaterSceneNodeCreateData& createData,
                                 const rstl::ncrc_ptr< CWaterSceneNodeData >& data)
: CRenderSceneNode(id, createData.mBase, data)
, mBounds(CAABox::skInvertedBox)
, mPlane(CUnitVector3f(0.f, -1.f, 0.f), 0.f)
, mShaderFlags(0)
, mShaderFlagsData(nullptr)
, mProjectedLightmapParams(nullptr)
, mRenderable(CTransform4f::skIdentity, *createData.mStore, createData.mModel, createData.mRequester,
              createData.mFeatures.Has(CWaterSceneNodeCreateData::kFF_BakedLightProbes) ? NBakedLighting::SAtlasLookup()
                                                                                       : createData.mAtlas)
, mCameraHeight(0.f)
, mMaterialReady(false)
, mIsSurface(createData.mFeatures.Has(CWaterSceneNodeCreateData::kFF_Surface))
, mReadsScene(false)
, mUseAsSortPlane(false)
, mSortDepthFx(false)
, mCullMode(ChooseCullMode(createData.mFeatures))
, mTransitionState(kT_None) {
  if (createData.mFeatures.Has(CWaterSceneNodeCreateData::kFF_Dynamics)) {
    mDynamics.emplace();
    const CVector3f& distances = createData.mMaterial.mFlowUpdateDistances;
    if (distances.GetX() >= 0.f || distances.GetY() >= 0.f) {
      mUpdateDistances = distances;
    }
  }
  mRenderable.SetReadyCallback(this, &CWaterSceneNode::ModelReadyCallback);
  SetupMaterialData(createData);
  mRenderable.UpdateModelReadiness(scene);
}

void CWaterSceneNode::ModelReadyCallback(const CWorldModelRenderable& renderable) {
  const CAABox bounds = renderable.GetBounds();
  const float width = bounds.GetMaxPoint().GetX() - bounds.GetMinPoint().GetX();
  const float depth = bounds.GetMaxPoint().GetZ() - bounds.GetMinPoint().GetZ();
  mSurfaceData.SetWaterSurfaceDimensions(CVector2f(width, depth));
  if (mProjectedLightmapParams != nullptr) {
    const float scaleX = FastReciprocalF(__builtin_fmaxf(width, 0.001f));
    const float scaleZ = FastReciprocalF(__builtin_fmaxf(depth, 0.001f));
    mProjectedLightmapParams->Color() = CColor4f(scaleX, -scaleZ, bounds.GetMinPoint().GetX() * -scaleX,
                                                 bounds.GetMinPoint().GetZ() * scaleZ + 1.f);
  }
  const CUnitVector3f normal(0.f, -1.f, 0.f);
  mPlane = CPlane(normal, CVector3f::Dot(renderable.GetLocalBounds().GetMaxPoint(), normal));
}

void CWaterSceneNode::SetupMaterialData(const CWaterSceneNodeCreateData& createData) {
  typedef CWaterSceneNodeCreateData TData;
  TMaterialData data;
  data.reserve(18);
  mRenderable.ClearBoundPadding();
  mShaderFlags = 0;
  const TData::TFeatureFlags features = createData.mFeatures;
  if (features.Has(TData::kFF_Waves) && SetupWaveSimMaterialData(createData, data)) {
    mShaderFlags |= kSF_Waves;
  }
  const SWaterialMaterialCreateData& material = createData.mMaterial;
  const bool isSurface = features.Has(TData::kFF_Surface);
  const bool hasLightmap = isSurface && material.mProjectedLightmap != gkInvalidAssetId;
  const bool hasRain =
      material.mRainDropRippleNoise != gkInvalidAssetId && isSurface && features.Has(TData::kFF_RainDrops);
  mReadsScene = isSurface && features.Has(TData::kFF_ReadsScene);
  mSortDepthFx = isSurface && features.Has(TData::kFF_ReadsScene) && features.Has(TData::kFF_SortDepthFx);
  mShaderFlags &= ~uint(kSF_Surface | kSF_RainDrops | kSF_6 | kSF_BakedLightProbes);
  mShaderFlags |= (isSurface ? kSF_Surface : 0) | (hasRain ? kSF_RainDrops : 0) |
                  (features.Has(TData::kFF_10) ? kSF_6 : 0) |
                  (features.Has(TData::kFF_BakedLightProbes) ? kSF_BakedLightProbes : 0);

  AddTextureToken(data, NMaterialWater::get_normal_map_id(), createData.mStore, material.mNormalMap.mTexture,
                  createData.mRequester, STextureUsageInfo());
  const CMaterialTextureTokenData* flowMap =
      AddTextureToken(data, NMaterialWater::get_source_flow_map_id(), createData.mStore, material.mFlowMap,
                      createData.mRequester, STextureUsageInfo());
  data.push_back(NEW CMaterialTextureRawData(NMaterialWater::get_flow_map_id(),
                                             rstl::ncrc_ptr< CGraphicsTextureToken >()));
  if (hasLightmap) {
    AddTextureToken(data, NMaterialWater::get_projected_lightmap_id(), createData.mStore, material.mProjectedLightmap,
                    createData.mRequester, STextureUsageInfo());
    mProjectedLightmapParams =
        NEW CMaterialColorData(NMaterialWater::get_projected_lightmap_params_id(), CColor4f(1.f, 1.f, 0.f, 0.f));
    mShaderFlags |= kSF_ProjectedLightmap;
    data.push_back(mProjectedLightmapParams);
  }
  if (mDynamics.valid()) {
    (*mDynamics).BuildDynamicsMaterial(flowMap, material.mFlowForce, material.xf0_, material.mFlowStepsPerSecond,
                                       mUpdateDistances.valid());
    (*mDynamics).SetSimulationRects(createData.mSimulationRects, flowMap->GetTexture()->GetDimensions2D());
  }
  SetupSurfaceParamsData(material, data);
  mShaderFlagsData = NEW CMaterialIntData(NMaterialWater::get_feature_flags_id(), int(mShaderFlags));
  data.push_back(mShaderFlagsData);
  if (hasRain) {
    SetupRainDropRippleMaterialData(createData, data);
  }
  mMaterial = rstl::single_ptr< CWaterMaterialInstanceData >(
      NEW CWaterMaterialInstanceData(NMaterialWater::get_function_desc().mTypeId, TMaterialFlags(), data));
  mFogParams = NMaterialFogParams::build_fog_params_water_volume_instance(0.f);
}

CWaterSceneNode::~CWaterSceneNode() {}

inline SWaterSurfaceParams* CWaterSceneNode::GetSurfaceParams() const {
  CMaterialData* data = mMaterial->ComplexData(NMaterialWater::get_surface_params_id());
  return data != nullptr ? &static_cast< TPODMaterialData< SWaterSurfaceParams >* >(data)->Get() : nullptr;
}

inline void CWaterSceneNode::StoreCollider(const SWaterColliders::SCollider& collider) {
  if (collider.mPosition.GetW() > 0.f) {
    const CVector4f impulse(collider.mImpulse.GetX(), collider.mImpulse.GetY(), collider.mImpulse.GetZ(),
                            ColliderFlowImpulse(collider.mPosition));
    (*mDynamics).StoreCollision(PlaceColliderInFlowSpace(collider.mPosition), impulse);
  }
}

void CWaterSceneNode::PullTransferData(CScene& scene) {
  CRenderSceneNode::PullTransferData(scene);
  if (!mActive) {
    return;
  }
  const CWaterSceneNodeData& data = static_cast< const CWaterSceneNodeData& >(*mData);
  mRenderable.SetTransform(data.mTransform);
  SetTime(data.mTime);
  mUseAsSortPlane = data.mUseAsSortPlane;
  if (mDynamics.valid()) {
    StoreCollider(data.mColliders.mColliders[0]);
    StoreCollider(data.mColliders.mColliders[1]);
  }
  if (mMaterial.get() != nullptr) {
    if (SWaterSurfaceParams* params = GetSurfaceParams()) {
      params->mColor = data.mColor;
      params->mFogColor = CVector3f(data.mFogColor.GetRed(), data.mFogColor.GetGreen(), data.mFogColor.GetBlue());
    }
  }
}

void CWaterSceneNode::SetTime(float time) {
  mWaveSim.SetTime(time);
  mSurfaceData.SetTime(time);
  if (mDynamics.valid()) {
    (*mDynamics).SetTime(time);
  }
}

float CWaterSceneNode::ColliderFlowImpulse(const CVector4f& impulse) { return impulse.GetW() * 0.8f + 0.f; }

CVector4f CWaterSceneNode::PlaceColliderInFlowSpace(const CVector4f& collider) {
  if (!mDynamics.valid() || collider.GetW() <= 0.f) {
    return CVector4f::skZeroVector;
  }
  const CVector3f position(collider.GetX(), collider.GetY(), collider.GetZ());
  const CAABox& size = mRenderable.GetLocalBounds();
  float radius = (collider.GetW() + 2.5f) / (size.GetMaxPoint().GetX() - size.GetMinPoint().GetX());
  const float texel = 1.f / float((*mDynamics).GetWidth());
  if (radius < texel && radius > 0.f) {
    radius = texel;
  }
  const CVector3f local = GetTransform().GetInverse() * position;
  const CVector3f& min = mRenderable.GetLocalBounds().GetMinPoint();
  const float x = local.GetX() - min.GetX();
  const float z = local.GetZ() - min.GetZ();
  const CAABox& across = mRenderable.GetLocalBounds();
  const float width = across.GetMaxPoint().GetX() - across.GetMinPoint().GetX();
  const CAABox& along = mRenderable.GetLocalBounds();
  const float depth = along.GetMaxPoint().GetZ() - along.GetMinPoint().GetZ();
  return CVector4f(x / width, 0.f, 1.f - z / depth, radius);
}

void CWaterSceneNode::HandleMsg(CScene& scene, const CSceneNodeMsg& msg) {
  switch (msg.GetMsg()) {
  case NSceneNode::kM_0:
    if (!mTransition.valid()) {
      const SFlowMapUpdateData& update = TUpdateFlowTextureMsg::Get(msg);
      const CMaterialData* params = mMaterial->GetComplexData(NMaterialWater::get_surface_params_id());
      const float strength =
          params != nullptr
              ? static_cast< const TPODMaterialData< SWaterSurfaceParams >* >(params)->Get().mFlowStrength
              : 1.f;
      mTransition = SWaterTransitionData(strength, update);
      mTransitionState = kT_Out;
    }
    break;
  default:
    break;
  }
}

void CWaterSceneNode::ProcessRenderQuery(const CSceneRenderQuery& query, CSceneRenderQueryResult& result) {}

void CWaterSceneNode::Simulate(CScene& scene, float dt) {
  CRenderSceneNode::Simulate(scene, dt);
  UpdateWaterTransition(dt);
}

void CWaterSceneNode::UpdateWaterTransition(float dt) {
  if (!(dt > 0.f)) {
    return;
  }
  switch (mTransitionState) {
  case kT_Out: {
    SWaterTransitionData& transition = *mTransition;
    const float half = transition.mUpdate.mDuration * 0.5f;
    const float time = transition.mTime + dt;
    transition.mTime = time < half ? time : half;
    if (SWaterSurfaceParams* params = GetSurfaceParams()) {
      const float t = half <= 0.f ? 1.f : CMath::Clamp(0.f, transition.mTime * FastReciprocalF(half), 1.f);
      params->mFlowStrength = transition.mStartStrength * (1.f - t);
    }
    if (transition.mTime == half) {
      UpdateFlowMap(transition.mUpdate);
      mTransitionState = kT_In;
      transition.mTime = 0.f;
    }
    break;
  }
  case kT_In: {
    SWaterTransitionData& transition = *mTransition;
    const float half = transition.mUpdate.mDuration * 0.5f;
    const float time = transition.mTime + dt;
    transition.mTime = time < half ? time : half;
    if (SWaterSurfaceParams* params = GetSurfaceParams()) {
      const float t = half <= 0.f ? 1.f : CMath::Clamp(0.f, transition.mTime * FastReciprocalF(half), 1.f);
      params->mFlowStrength = t * transition.mUpdate.mStrength;
    }
    if (transition.mTime == half) {
      mTransitionState = kT_None;
      mTransition.clear();
    }
    break;
  }
  default:
    break;
  }
}

void CWaterSceneNode::PreRenderForScene(CScene& scene) {
  CRenderSceneNode::PreRenderForScene(scene);
  mRenderable.UpdateModelReadiness(scene);
  CheckMaterialReadiness();
  if (mRenderable.IsReady()) {
    mBounds = mRenderable.CRenderable::GetBounds();
    mRenderable.PreRenderForScene();
  }
}

void CWaterSceneNode::CheckMaterialReadiness() {
  if (!mMaterialReady && mMaterial->IsReady()) {
    mMaterialReady = true;
  }
}

void CWaterSceneNode::PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                    const CSceneRenderContext& renderContext, CSceneRenderBins& bins) {
  CRenderSceneNode::PreRenderForContextConcurrent(scene, context, renderContext, bins);
  if (!mMaterialReady) {
    return;
  }
  UpdateSurfaceDynamics(context, renderContext);
  x31_2_ = CheckNodePassesQuery(*renderContext.mQuery, GetWorldBounds());
  if (!x31_2_) {
    return;
  }
  const CPlane plane = TransformPlane(mPlane, mRenderable.GetTransform());
  mCameraHeight = plane.GetHeight(scene.GetDrawCamera()->GetCameraToWorld().GetTranslation());
  if (mIsSurface && mUseAsSortPlane && !bins.Sort(kSRS_Sorted).IsSortPlaneValid()) {
    const CPlane below(-plane.GetNormal(), -plane.GetConstant());
    bins.Sort(kSRS_Sorted).SetSortPlane(below);
    bins.Sort(kSRS_DelayedSorted).SetSortPlane(below);
    if (mSortDepthFx) {
      bins.Sort(kSRS_DepthFxSorted).SetSortPlane(below);
    }
  }
  bins.Flags().Set(NSceneRenderContext::kF_ReadsDepth, true);
  if (mReadsScene) {
    bins.Flags().Set(NSceneRenderContext::kF_0, true);
    bins.Flags().Set(NSceneRenderContext::kF_ReadsDepthFx, true);
    bins.Flags().Set(NSceneRenderContext::kF_RedrawDepthFx, true);
  }
  if (!mPreRendered) {
    mPreRendered = true;
    mRenderable.PreRenderForFirstVisible(scene);
  }
  mRenderable.PreRenderForContext(scene, renderContext, GetFrustumForNode(*renderContext.mQuery), bins);

  const NSceneRenderSort::ESortType type = (mShaderFlagsData->GetValue() & kSF_Surface) != 0
                                               ? NSceneRenderSort::kST_FromCamera
                                               : (mCameraHeight >= 0.f ? NSceneRenderSort::kST_BelowPlane
                                                                       : NSceneRenderSort::ESortType(4));
  CAABox bounds = CAABox::skInvertedBox;
  if (mReadsScene) {
    CSceneRenderSort& sort = bins.Sort(kSRS_DepthFxSorted);
    const NSceneRenderSort::ESortType oldType = sort.GetSortType();
    sort.SetSortType(type);
    mRenderable.AddAllMeshes(sort, *this, &bounds);
    sort.SetSortType(oldType);
  }
  CSceneRenderSort& sort = bins.Sort(kSRS_Sorted);
  const NSceneRenderSort::ESortType oldType = sort.GetSortType();
  sort.SetSortType(type);
  mRenderable.AddAllMeshes(sort, *this, nullptr);
  SetupViewspacePlaneParams(context);
  sort.SetSortType(oldType);
}

void CWaterSceneNode::UpdateSurfaceDynamics(CGraphicsDeviceContext& context,
                                            const CSceneRenderContext& renderContext) {
  if (!mDynamics.valid()) {
    mMaterial->BindTextureData(NMaterialWater::get_flow_map_id(), CFluidSurfaceDynamicsSim::GetNeutralDensityTexture());
    return;
  }
  CFluidSurfaceDynamicsSim& dynamics = *mDynamics;
  const bool initial =
      dynamics.HasInitialDensity() && CheckCameraOutsideSimulationUpdateBounds(renderContext.mLodParams);
  const rstl::ncrc_ptr< CGraphicsTextureToken > texture = dynamics.Update(context, renderContext, initial);
  if (texture.get() != nullptr) {
    mMaterial->BindTextureData(NMaterialWater::get_flow_map_id(), texture);
  }
}

CAABox CWaterSceneNode::GetWorldBounds() const {
  return mRenderable.GetPaddedLocalBounds().GetTransformedAABox(mRenderable.GetTransform());
}

void CWaterSceneNode::SetupViewspacePlaneParams(const CGraphicsDeviceContext& context) const {
  const CTransform4f modelToView = context.GetTransformCache().GetWorldToView() * mRenderable.GetTransform();
  const CPlane plane = TransformPlane(mPlane, modelToView);
  const CUnitVector3f& normal = plane.GetNormal();
  CWaterSurfaceData(mSurfaceData)
      .SetViewspaceWaterPlane(CVector4f(normal.GetX(), normal.GetY(), normal.GetZ(), plane.GetConstant()));
}

void CWaterSceneNode::RenderDepthSortedEntry(const CScene& scene, CGraphicsDeviceContext& context,
                                             CSceneRenderContext& renderContext,
                                             const SSceneRenderSortEntry& entry) const {
  if (const CMaterialInstance* fogParams = GetFogParamsOverride(renderContext)) {
    CMaterialInstance instance;
    instance.Append(fogParams);
    instance.Append(mFogParams.get());
    const CScopedCullMode cullMode(context, ECullMode(mCullMode));
    const CModelRenderState state;
    CModelRenderableDrawContext drawContext(&renderContext, &instance, renderContext.mFallbackMaterialInstance, &state,
                                            nullptr, nullptr, 1, 0);
    mRenderable.RenderSortEntryNoState(context, renderContext, drawContext, entry, mGroupId);
    return;
  }
  if (!renderContext.mBins.GetFlags().Has(NSceneRenderContext::kF_DrawTransparent)) {
    return;
  }
  const bool fourthPass = renderContext.mPass == EMaterialPass(4);
  mShaderFlagsData->SetValue(int((mShaderFlags & ~uint(kSF_CameraAbove | kSF_FourthPass)) |
                                 (fourthPass ? kSF_FourthPass : 0) | (mCameraHeight >= 0.f ? kSF_CameraAbove : 0)));
  CMaterialInstance instance;
  instance.Append(renderContext.mMaterialInstance);
  instance.Append(mMaterial.get());
  if ((mShaderFlags & kSF_BakedLightProbes) != 0) {
    if (const CBakedLightingManager* lighting = renderContext.mBakedLighting) {
      instance.Append(lighting->GetBakedLightingProbeTextureMtrl());
      instance.Append(lighting->GetModulationColor());
    }
  }
  NDepthFx::inject_analytic_depth_fx_data(renderContext, instance);
  rstl::optional_object< CSceneRenderContext::CScopedMaterialPass > pass;
  if (fourthPass) {
    pass.emplace(renderContext, EMaterialTechnique(1), renderContext.mPass);
  }
  CModelRenderUtil::BindTransparentMeshState(context, ECompareFunction(4));
  const CModelRenderState state;
  CModelRenderableDrawContext drawContext(&renderContext, &instance, renderContext.mFallbackMaterialInstance, &state,
                                          nullptr, nullptr, 1, 0);
  const CScopedCullMode cullMode(context, ECullMode(mCullMode));
  mRenderable.RenderSortEntryNoState(context, renderContext, drawContext, entry, mGroupId);
}

const CMaterialInstance* CWaterSceneNode::GetFogParamsOverride(const CSceneRenderContext& renderContext) {
  const CMaterialInstance* instance = renderContext.mMaterialInstance;
  if (instance != nullptr && CMaterialExec::MaterialHandleIsOfValue(
                                 instance->GetMaterialHandle(), {NMaterialFogParams::get_function_desc().mTypeId})) {
    return instance;
  }
  return nullptr;
}

const CAABox& CWaterSceneNode::GetBounds() const { return mBounds; }

const CTransform4f& CWaterSceneNode::GetTransform() const { return mRenderable.GetTransform(); }

CSceneNodeMsg CWaterSceneNode::BuildUpdateFlowTextureMsg(const SFlowMapUpdateData& data) {
  return TUpdateFlowTextureMsg::Build(data);
}

bool CWaterSceneNode::SetupWaveSimMaterialData(const CWaterSceneNodeCreateData& createData, TMaterialData& data) {
  const SWaterSceneNodeWaveParams& first = createData.mMaterial.mWaves[0];
  const SWaterSceneNodeWaveParams& second = createData.mMaterial.mWaves[1];
  const float x = __builtin_fabsf(first.x8_) + __builtin_fabsf(second.x8_);
  const float height = __builtin_fabsf(first.mHeight) + __builtin_fabsf(second.mHeight);
  if (x < 0.00001f && height < 0.00001f) {
    return false;
  }
  mRenderable.SetBoundPadding(CVector3f(x, height, x));
  const float firstFrequency = FastReciprocalF(first.mLength);
  const float secondFrequency = FastReciprocalF(second.mLength);
  const float twoPi = 2.f * CMath::skPi;
  SWaterWaveParams params;
  params.mDirections[0] = second.mDirection;
  params.mDirections[1] = first.mDirection;
  params.mWaves[0].x0_ = first.x8_;
  params.mWaves[0].mHeight = first.mHeight;
  params.mWaves[0].mPhase = 0.f;
  params.mWaves[0].mFrequency = twoPi * firstFrequency;
  params.mWaves[1].x0_ = second.x8_;
  params.mWaves[1].mHeight = second.mHeight;
  params.mWaves[1].mPhase = 0.f;
  params.mWaves[1].mFrequency = twoPi * secondFrequency;
  TPODMaterialData< SWaterWaveParams >* waveData =
      NEW TPODMaterialData< SWaterWaveParams >(NMaterialWater::get_wave_params_id(), params);
  mWaveSim.mParams = &waveData->Get();
  mWaveSim.mSpeeds[0] = first.mSpeed * twoPi * firstFrequency;
  mWaveSim.mSpeeds[1] = second.mSpeed * twoPi * secondFrequency;
  data.push_back(waveData);
  return true;
}

void CWaterSceneNode::SetupSurfaceParamsData(const SWaterialMaterialCreateData& material, TMaterialData& data) {
  const uint width = mDynamics.valid() ? (*mDynamics).GetWidth() : 1;
  const uint height = mDynamics.valid() ? (*mDynamics).GetHeight() : 1;
  const float gloss = CGraphicsMath::CalculateGlossFromRoughness(material.mRoughness);
  SWaterSurfaceParams params;
  params.mTime = 0.f;
  params.mGloss = gloss;
  params.x8_ = FastReciprocalF(AtLeast(material.x7c_, 0.001f));
  params.mNormalMapRepeats = material.mNormalMap.mScale;
  params.mNormalMapVelocity = material.mNormalMap.mVelocity;
  params.x18_ = material.mNormalMap.x18_;
  params.mGloss2 = gloss;
  params.mColor = material.mColor;
  params.x30_ = material.x60_;
  params.x34_ = material.x80_;
  params.mFlowTexelSize = CVector2f(width != 0 ? FastReciprocalF(float(width)) : 1.f,
                                    height != 0 ? FastReciprocalF(float(height)) : 1.f);
  params.x40_ = CVector2f(material.xe8_.GetX(), -material.xe8_.GetY());
  params.x48_ = FastReciprocalF(AtLeast(material.xf4_, 0.001f));
  params.mFlowStrength = mDynamics.valid() ? material.mFlowStrength : 0.f;
  params.mViewspacePlane = CVector4f(0.f, 0.f, 0.f, 0.f);
  params.x60_ = CVector3f(1.f, 1.f, 1.f);
  params.x6c_ = material.x84_;
  params.mFogColor =
      CVector3f(material.mFogColor.GetRed(), material.mFogColor.GetGreen(), material.mFogColor.GetBlue());
  params.mFogDensity = FastReciprocalF(AtLeast(material.mFogDistance, 0.001f));
  TPODMaterialData< SWaterSurfaceParams >* surfaceData =
      NEW TPODMaterialData< SWaterSurfaceParams >(NMaterialWater::get_surface_params_id(), params);
  mSurfaceData.mNormalMapScale = material.mNormalMap.mScale;
  mSurfaceData.mParams = &surfaceData->Get();
  data.push_back(surfaceData);
}

void CWaterSceneNode::SetupRainDropRippleMaterialData(const CWaterSceneNodeCreateData& createData,
                                                      TMaterialData& data) {
  const CObjectId& noise = createData.mMaterial.mRainDropRippleNoise;
  float texelWidth = 0.f;
  float texelHeight = 0.f;
  if (noise != gkInvalidAssetId) {
    const CToken token = createData.mStore->GetObj(NTextureFormat::build_texture_tag(noise, createData.mRequester));
    CMaterialTextureTokenData* noiseData =
        NEW CMaterialTextureTokenData(NMaterialWater::get_rain_drop_ripple_noise_id(),
                                      TCachedToken< CGraphicsTextureToken >(token), STextureUsageInfo());
    if (const CGraphicsTextureToken* texture = noiseData->GetTexture()) {
      const int width = int(texture->GetWidth());
      const int height = int(texture->GetHeight());
      texelWidth = width > 0 ? 1.f / float(width) : 0.f;
      texelHeight = height > 0 ? 1.f / float(height) : 0.f;
    }
    data.push_back(noiseData);
  }
  SWaterRainDropParams params = createData.mMaterial.mRainDrops;
  params.mTexelSize = CVector2f(texelWidth, texelHeight);
  data.push_back(NEW TPODMaterialData< SWaterRainDropParams >(NMaterialWater::get_rain_drop_params_id(), params));
}

bool CWaterSceneNode::CheckCameraOutsideSimulationUpdateBounds(const NModelLod::CPickParams& params) const {
  if (!mUpdateDistances.valid()) {
    return false;
  }
  const CVector3f offset =
      (GetWorldBounds().GetCenterPoint() - params.mCamera.GetTranslation()) * params.mDistanceScale;
  const CVector3f& distances = *mUpdateDistances;
  const bool outsideX = distances.GetX() >= 0.f && offset.GetX() * offset.GetX() > distances.GetX() * distances.GetX();
  const bool outsideY = distances.GetY() >= 0.f && offset.GetY() * offset.GetY() > distances.GetY() * distances.GetY();
  const bool outsideZ = distances.GetZ() >= 0.f && offset.GetZ() * offset.GetZ() > distances.GetZ() * distances.GetZ();
  return outsideX || outsideY || outsideZ;
}

void CWaterSceneNode::UpdateFlowMap(const SFlowMapUpdateData& update) {
  const rstl::strong_ptr< IObjectStore > store = CStoreManager::GetStoreById(update.mStoreId).lock();
  if (store.get() == nullptr || update.mTexture == gkInvalidAssetId) {
    mTransitionState = kT_None;
    return;
  }
  CWaterMaterialInstanceData& material = *mMaterial;
  const CToken token = store->GetObj(NTextureFormat::build_texture_tag(update.mTexture, update.mRequester));
  if (!token.HasLoaded()) {
    mTransitionState = kT_None;
    return;
  }
  const EMaterialDataId flowMapId = NMaterialWater::get_source_flow_map_id();
  CMaterialTextureTokenData* flowMap =
      NEW CMaterialTextureTokenData(flowMapId, TCachedToken< CGraphicsTextureToken >(token), STextureUsageInfo());
  material.ReplaceSourceFlowMap(flowMap);
  if (mDynamics.valid()) {
    (*mDynamics).UpdateDynamicsMaterial(material.GetTextureData(NMaterialWater::get_source_flow_map_id()),
                                        update.mForce, update.mStepsPerSecond);
  }
}
