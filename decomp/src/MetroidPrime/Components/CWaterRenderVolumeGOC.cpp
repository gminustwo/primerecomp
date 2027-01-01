#include "MetroidPrime/Components/CWaterRenderVolumeGOC.hpp"

#include "Kyoto/Graphics/NRenderSceneNodeProxyUtil.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CAABox2i.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/SceneNodeHelpers.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/NGameWaterUtilities.hpp"
#include "MetroidPrime/NLightLoaders.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWaterRenderVolume.hpp"
#include "rstl/algorithm.hpp"

COMPONENT_CASTS_SOURCE(CWaterRenderVolumeGOC, 0x23c5dff4)

COMPONENT_TYPE_SOURCE(CWaterRenderVolumeGOC, 0x23c5dff4)

COMPONENT_INTERFACE_SOURCE(CWaterRenderVolumeGOC, 0x23c5dff4)

void CWaterRenderVolumeGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x81dc1819:
    OnAction_DisableCameraClamp(mgr, msg);
    break;
  case 0x86f83d65:
    OnAction_EnableCameraClamp(mgr, msg);
    break;
  case 0x8de2249f:
    OnAction_EnableUseAsSortPlane(mgr, msg);
    break;
  case 0xb48572fc:
    OnAction_DisableUseAsSortPlane(mgr, msg);
    break;
  }
}

void CWaterRenderVolumeGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->RenderState().Connect(mUpdateRenderStateSlot);
  mUpdateRenderStateSlot.SetActive(IsReallyActive());
}

CWaterRenderVolumeGOC::CWaterRenderVolumeGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mUpdateRenderStateSlot(*this, &CWaterRenderVolumeGOC::UpdateRenderState)
, mVolumeBounds(CAABox::skInvertedBox)
, mAllowUseAsSortPlane(Properties< SLdrWaterRenderVolume >().mWaterFeatureFlags.x4_)
, mSurfaceOffset(0.f) {}

CWaterRenderVolumeGOC::~CWaterRenderVolumeGOC() {}

void CWaterRenderVolumeGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mSceneNode.reset();
  mCurtainNode.reset();
  mUpdateRenderStateSlot.Disconnect();
  if (IGameObjectSmallList* const volumes =
          EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_WaterRenderVolumes)) {
    volumes->RemoveObject(*this);
  }
}

void CWaterRenderVolumeGOC::OnAction_EnableCameraClamp(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mCurtainNode.get() != nullptr) {
    mCurtainNode->SetCameraClamp(true);
  }
}

void CWaterRenderVolumeGOC::OnAction_DisableCameraClamp(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mCurtainNode.get() != nullptr) {
    mCurtainNode->SetCameraClamp(false);
  }
}

void CWaterRenderVolumeGOC::OnAction_EnableUseAsSortPlane(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mSceneNode.get() != nullptr) {
    mAllowUseAsSortPlane = true;
    mSceneNode->SetUseAsSortPlane(true);
  }
}

void CWaterRenderVolumeGOC::OnAction_DisableUseAsSortPlane(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mSceneNode.get() != nullptr) {
    mAllowUseAsSortPlane = false;
    mSceneNode->SetUseAsSortPlane(false);
  }
}

void CWaterRenderVolumeGOC::UpdateRenderState(const CStateManager& mgr) {
  const float time = mgr.GameData()->GetSurfaceTime();
  if (mSceneNode.get() != nullptr) {
    mSceneNode->SetTransform(GetSurfaceTransform());
    mSceneNode->SetTime(time);
  }
  if (mCurtainNode.get() != nullptr) {
    mCurtainNode->SetTransform(ScaledTransformOf(*EntityGOC()));
    mCurtainNode->SetTime(time);
  }
}

void CWaterRenderVolumeGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  RebuildRenderNode(mgr, IsReallyActive());
}

void CWaterRenderVolumeGOC::RebuildRenderNode(const CStateManager& mgr, bool active) {
  const CEntityGOC& entity = *EntityGOC();
  const SLdrWaterRenderVolume& properties = Properties< SLdrWaterRenderVolume >();
  const SLdrWaterMaterialData& material = properties.mWaterMaterialData;
  const SLdrWaterFeatureFlags& flags = properties.mWaterFeatureFlags;
  mSceneNode.reset();
  mCurtainNode.reset();
  mVolumeBounds = CAABox::skInvertedBox;
  mSurfaceBounds.clear();
  mCurtainBounds.clear();

  if (properties.x8_ == CObjectId::Invalid()) {
    if (properties.x18_ == CObjectId::Invalid()) {
      return;
    }
  } else if (material.mWaterNormalMap.x0_ == CObjectId::Invalid() ||
             material.mWaterFlow.x0_ == CObjectId::Invalid()) {
    return;
  }
  const SWaterialMaterialCreateData materialData =
      NGameWaterUtilities::get_material_create_data(material, properties.x34_, properties.x48_);

  typedef CWaterSceneNodeCreateData TData;
  TData::TFeatureFlags features;
  features.Set(TData::kFF_Surface, true);
  features.Set(TData::kFF_Waves, flags.x0_);
  features.Set(TData::kFF_CullFront, flags.x1_);
  features.Set(TData::kFF_CullBack, flags.x2_);
  features.Set(TData::kFF_RainDrops, flags.x5_);
  features.Set(TData::kFF_ReadsScene, flags.x6_);
  features.Set(TData::kFF_SortDepthFx, flags.x7_);
  features.Set(TData::kFF_Dynamics, flags.x8_);
  features.Set(TData::kFF_10, flags.x9_);
  features.Set(TData::kFF_BakedLightProbes, flags.xa_);
  if (properties.x8_ == CObjectId::Invalid() || (!flags.x1_ && !flags.x2_)) {
    return;
  }

  rstl::reserved_vector< CAABox2i, 8 > rects;
  const int count = rstl::min_val(int(material.mWaterFlow.x10_.size()), 8);
  for (int i = 0; i < count; ++i) {
    const SLdrFluidSurfaceSimRect& rect = material.mWaterFlow.x10_[i];
    const int x0 = rect.x0_;
    const int y0 = rect.x4_;
    const int x1 = rect.x8_;
    const int y1 = rect.xc_;
    rects.push_back(CAABox2i(rstl::min_val(x0, x1), rstl::min_val(y0, y1), rstl::max_val(x0, x1),
                             rstl::max_val(y0, y1)));
  }
  const CWaterSceneNodeCreateData data(CRenderSceneNodeCreateData(""), *gpResourceStore, properties.x8_,
                                       EntityGOC()->GetAreaAssetId(), materialData,
                                       NBakedLighting::GetBakedLightingAtlasInfo(*this), rects, features);
  mSceneNode.reset(CWaterSceneNodeProxy::Build(NGOCUtils::get_render_scene(mgr, *this, NRenderGOC::kRTS_World), data,
                                               GetSurfaceTransform(), active));
  mSceneNode->SetUseAsSortPlane(flags.x4_);
  const CAABox bounds = NRenderSceneNodeProxyUtil::get_local_world_model_render_bounds(*gpResourceStore, properties.x8_,
                                                                                       entity.GetAreaAssetId());
  mVolumeBounds.AccumulateBounds(bounds.GetMinPoint());
  mVolumeBounds.AccumulateBounds(bounds.GetMaxPoint());
  mSurfaceBounds = bounds;
}

void CWaterRenderVolumeGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IGameObjectSmallList* const volumes =
          EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_WaterRenderVolumes)) {
    volumes->AddObject(mgr.ObjectManager(), *this, false);
  }
}

void CWaterRenderVolumeGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  if (mSceneNode.get() != nullptr) {
    mSceneNode->SetActive(active);
  }
  if (mCurtainNode.get() != nullptr) {
    mCurtainNode->SetActive(active);
  }
  mUpdateRenderStateSlot.SetActive(active);
}

CAABox CWaterRenderVolumeGOC::GetVolumeBounds() const {
  return mVolumeBounds.GetTransformedAABox(EntityGOC()->Placement().mTransform);
}

rstl::optional_object< CAABox > CWaterRenderVolumeGOC::GetSurfaceBounds() const {
  if (mSurfaceBounds.valid()) {
    return mSurfaceBounds->GetTransformedAABox(ScaledTransformOf(*EntityGOC()));
  }
  return rstl::optional_object< CAABox >();
}

rstl::optional_object< CAABox > CWaterRenderVolumeGOC::GetCurtainBounds() const {
  if (mCurtainBounds.valid()) {
    return mCurtainBounds->GetTransformedAABox(EntityGOC()->Placement().mTransform);
  }
  return rstl::optional_object< CAABox >();
}

bool CWaterRenderVolumeGOC::GetAllowUseAsSortPlane() const {
  return mAllowUseAsSortPlane && mSceneNode.get() != nullptr && mSceneNode->IsActive();
}

void CWaterRenderVolumeGOC::SetFlowMapParameters(const SFlowMapUpdateData& flowMapUpdateData) {
  if (mSceneNode.get() != nullptr) {
    mSceneNode->SetFlowMapData(flowMapUpdateData);
  }
}

void CWaterRenderVolumeGOC::SetTransitionState(const SWaterTransitionState& waterTransitionState) {
  if (mSceneNode.get() != nullptr) {
    mSceneNode->SetTransitionState(waterTransitionState);
  }
}

SWaterTransitionState CWaterRenderVolumeGOC::GetTransitionState() const {
  if (mSceneNode.get() != nullptr) {
    return mSceneNode->GetTransitionState();
  }
  return SWaterTransitionState();
}

void CWaterRenderVolumeGOC::SetSurfaceOffset(float offset) {
  if (mSurfaceOffset != offset) {
    mSurfaceOffset = offset;
    if (mSceneNode.get() != nullptr) {
      mSceneNode->SetTransform(GetSurfaceTransform());
    }
  }
}

CTransform4f CWaterRenderVolumeGOC::GetSurfaceTransform() const {
  const CTransform4f& xf = EntityGOC()->Placement().mTransform;
  if (mSurfaceOffset == 0.f && !mSurfaceRotation.valid()) {
    return xf;
  }
  CTransform4f surface = xf;
  surface.Set(1, 3, mSurfaceOffset + surface.Get(1, 3));
  if (mSurfaceRotation.valid()) {
    surface.SetRotation(*mSurfaceRotation);
  }
  return surface;
}

void CWaterRenderVolumeGOC::AddCollider(const CVector3f& pos, float scale) {
  if (mSceneNode.get() != nullptr) {
    mSceneNode->AddCollider(pos, scale);
  }
}

void CWaterRenderVolumeGOC::ClearColliders() {
  if (mSceneNode.get() != nullptr) {
    mSceneNode->ClearColliders();
  }
}

COMPONENT_CONSTRUCT(CWaterRenderVolumeGOC)
COMPONENT_SIZE(CWaterRenderVolumeGOC)

CGameObjectComponent* LoadWaterRenderVolumeGOC(CInputStream& in, SGOComponentInfo& info) {
  return NScriptLoader::ConstructComponent< CWaterRenderVolumeGOC >(in, info);
}
