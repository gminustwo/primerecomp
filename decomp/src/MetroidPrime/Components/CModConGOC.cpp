#include "MetroidPrime/Components/CModConGOC.hpp"

#include "Collision/CCollidableObject.hpp"
#include "Collision/CCollisionMaterial.hpp"
#include "Collision/CCollisionModConAdapter.hpp"
#include "Kyoto/CResourceStore.hpp"
#include "Kyoto/Graphics/CDecalContextSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CModConSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CSceneProxy.hpp"
#include "Kyoto/Graphics/SDecalDesc.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "MetroidPrime/CGameOcclusionManager.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrModCon.hpp"

COMPONENT_CASTS_SOURCE(CModConGOC, 0x451740eb)

CModConGOC::CModConGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mUpdateBeforeRenderStateSlot(*this, &CModConGOC::UpdateBeforeRenderState)
, mUpdateRenderStateSlot(*this, &CModConGOC::UpdateRenderState)
, mSceneVisibilityChangedSlot(*this, &CModConGOC::SceneVisibilityChanged)
, mPhysicsObject(kInvalidPhysicsObjectId)
, mInList(false)
, mDecalsBuilt(false)
, mShouldRender(true) {}

CModConGOC::~CModConGOC() {}

COMPONENT_TYPE_SOURCE(CModConGOC, 0x451740eb)

COMPONENT_INTERFACE_SOURCE(CModConGOC, 0x451740eb)

void CModConGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  }
}

void CModConGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->BeforeRenderState().Connect(mUpdateBeforeRenderStateSlot);
  mUpdateBeforeRenderStateSlot.SetActive(IsReallyActive());
  EntityGOC()->GetArea()->RenderState().Connect(mUpdateRenderStateSlot);
  mUpdateRenderStateSlot.SetActive(IsReallyActive());
  EntityGOC()->GetArea()->SceneVisibility().Connect(mSceneVisibilityChangedSlot);
  mSceneVisibilityChangedSlot.SetActive(IsReallyActive());
}

void CModConGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  if (mInList) {
    EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_ModCons)->RemoveObject(*this);
    mInList = false;
  }
  mSceneNode.reset();
  CPhysicsWorld* const world = mgr.PhysicsWorld();
  mWorldModels.clear();
  world->DeletePhysicsObject(mPhysicsObject);
  RemoveModConDecals(mgr);
  mUpdateBeforeRenderStateSlot.Disconnect();
  mUpdateRenderStateSlot.Disconnect();
  mSceneVisibilityChangedSlot.Disconnect();
}

void CModConGOC::UpdateBeforeRenderState(CStateManager& mgr) {
  if (mSceneNode.get() != nullptr) {
    const bool active = IsReallyActive() && mShouldRender;
    mSceneNode->SetActive(active);
    for (TWorldModelNodePtr& node : mWorldModels) {
      node->SetActive(active);
    }
  }
}

void CModConGOC::UpdateRenderState(const CStateManager& mgr) {}

void CModConGOC::SceneVisibilityChanged(CStateManager& mgr, bool visible) {
  if (visible && !mDecalsBuilt && mModCon.valid()) {
    const CTransform4f xf = EntityGOC()->GetArea()->GetTransform();
    BuildModConDecals(mgr, xf, *mModCon);
  }
}

void CModConGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  const bool active = IsReallyActive();
  CEntityGOC* const entity = EntityGOC();
  const CTransform4f xf = entity->GetArea()->GetTransform();
  if (Properties< SLdrModCon >().x8_ != CObjectId::Invalid()) {
    mModCon.assign(
        gpResourceStore->GetObj(CObjectTag(NModConFormat::CModConData::ResType(), Properties< SLdrModCon >().x8_,
                                           EntityGOC()->GetAreaAssetId(), nullptr)));
  }
  const CModConSceneNodeCreateData data(
      CRenderSceneNodeCreateData(""), gpResourceStore, Properties< SLdrModCon >().x8_, entity->GetAreaAssetId(),
      mgr.OcclusionManager()->GetOcclusionId(*this, EntityGOC()->GetAreaId(), NOcclusion::kNT_Shared));
  mSceneNode.reset(CModConSceneNodeProxy::sModConSceneNodeProxyBuilder(
      NGOCUtils::get_render_scene(
          mgr, *this, NRenderGOC::ERenderTargetScene(int(Properties< SLdrModCon >().mRenderTargetScene))),
      data, xf, active));
  if (mModCon.valid()) {
    CToken& modCon = *mModCon;
    modCon.Lock();
    mPhysicsObject = BuildModConPhysicsObject(mgr, xf, modCon);
    if (CPhysicsObject* const object = mgr.PhysicsWorld()->PhysicsObjectById(mPhysicsObject)) {
      EntityGOC()->GetArea()->AccumulateStaticCollisionBounds(object->GetTransformedCollisionBounds());
      object->State().SetActive(active);
    }
    BuildWorldModels(mgr, xf, modCon);
  }
}

TPhysicsObjectId CModConGOC::BuildModConPhysicsObject(CStateManager& mgr, const CTransform4f& xf,
                                                      const CToken& modCon) const {
  const TLockedToken< NModConFormat::CModConData > data(modCon);
  if (const NModConFormat::IModConCollisionTreeData* const collision = data->mCollision.get()) {
    CPhysicsWorld* const world = mgr.PhysicsWorld();
    const rstl::ncrc_ptr< CAABoxCollisionTree > tree = CCollisionModConAdapter::GetTreeFromData(*collision);
    if (tree->GetTriangleCount() != 0) {
      CCollisionMaterial material = CCollisionMaterial::EmptyCollisionMaterial();
      material.AddFilters(0x10);
      const rstl::vector< CCollisionMaterial >& materials = tree->GetMaterialVector();
      if (!materials.empty()) {
        CCollisionMaterial common = CCollisionMaterial::FullCollisionMaterial();
        for (const CCollisionMaterial& each : materials) {
          common.IntersectWith(each);
        }
        material.UnionWith(common);
      }
      return world->CreateStaticPhysicsObject(tree, material, xf, GetUniqueId(), EntityGOC()->GetAreaId());
    }
  }
  return kInvalidPhysicsObjectId;
}

void CModConGOC::BuildWorldModels(CStateManager& mgr, const CTransform4f& xf, const CToken& modCon) {
  const TLockedToken< NModConFormat::CModConData > data(modCon);
  const uint count = data->mWorldVisuals.size();
  const NModConFormat::CModConWorldVisual* const visuals = data->mWorldVisuals.data();
  const NBakedLighting::SAtlasLookup* const lookups = data->mWorldAtlasLookups.data();
  const bool baked = data->mWorldAtlasLookups.size() != 0;
  const bool active = IsReallyActive();
  mWorldModels.reserve(count);
  for (uint i = 0; i < count; ++i) {
    const NBakedLighting::SAtlasLookup atlas = baked ? lookups[i] : NBakedLighting::SAtlasLookup();
    const NModConFormat::CModConWorldVisual& visual = visuals[i];
    const CModelSceneNodeCreateData createData(
        CRenderSceneNodeCreateData(""), gpResourceStore, visual.mId, EntityGOC()->GetAreaAssetId(),
        CModelLightingData::Default(), atlas, SRenderMaterialOverrideData(), SRenderDepthBiasOverrideData(),
        NModelSceneNode::TFlags(), 0.f, uint(-1));
    const CTransform4f placed = xf * visual.mTransform;
    mWorldModels.push_back(TWorldModelNodePtr(CWorldModelSceneNodeProxy::sWorldModelSceneNodeProxyBuilder(
        NGOCUtils::get_render_scene(
            mgr, *this, NRenderGOC::ERenderTargetScene(int(Properties< SLdrModCon >().mRenderTargetScene))),
        createData, placed, active)));
  }
}

void CModConGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IsReallyActive()) {
    EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_ModCons)->AddObject(mgr.ObjectManager(), *this, false);
    mInList = true;
  }
}

void CModConGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  if (mSceneNode.get() != nullptr) {
    mSceneNode->SetActive(active);
  }
  if (CPhysicsObject* const object = mgr.PhysicsWorld()->PhysicsObjectById(mPhysicsObject)) {
    object->State().SetActive(active);
  }
  for (TWorldModelNodePtr& node : mWorldModels) {
    node->SetActive(active);
  }
  if (CDecalContextSceneNodeProxy* const decals = mgr.SceneManager()->DecalManager()) {
    for (const uint decal : mDecals) {
      decals->SetDecalActivation(decal, active);
    }
  }
  if (active) {
    if (!mInList) {
      EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_ModCons)->AddObject(mgr.ObjectManager(), *this, false);
      mInList = true;
    }
  } else if (mInList) {
    EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_ModCons)->RemoveObject(*this);
    mInList = false;
  }
  mUpdateBeforeRenderStateSlot.SetActive(active);
  mUpdateRenderStateSlot.SetActive(active);
  mSceneVisibilityChangedSlot.SetActive(active);
}

void CModConGOC::AreaMoved(CStateManager& mgr, const CVector3f& offset) {
  CGameObjectComponent::AreaMoved(mgr, offset);
  const CTransform4f xf = EntityGOC()->GetArea()->GetTransform();
  if (mPhysicsObject != kInvalidPhysicsObjectId) {
    mgr.PhysicsWorld()->DeletePhysicsObject(mPhysicsObject);
    mPhysicsObject = kInvalidPhysicsObjectId;
  }
  mPhysicsObject = BuildModConPhysicsObject(mgr, xf, *mModCon);
  if (CPhysicsObject* const object = mgr.PhysicsWorld()->PhysicsObjectById(mPhysicsObject)) {
    EntityGOC()->GetArea()->AccumulateStaticCollisionBounds(object->GetTransformedCollisionBounds());
    object->State().SetActive(IsReallyActive());
  }
  if (mSceneNode.get() != nullptr) {
    CTransform4f moved = mSceneNode->GetTransform();
    moved.AddTranslation(offset);
    mSceneNode->SetTransform(moved);
  }
}

void CModConGOC::RemoveModConDecals(CStateManager& mgr) {
  if (CDecalContextSceneNodeProxy* const decals = mgr.SceneManager()->DecalManager()) {
    for (const uint decal : mDecals) {
      decals->RemoveDecal(decal);
    }
  }
  mDecals.clear();
}

void CModConGOC::BuildModConDecals(CStateManager& mgr, const CTransform4f& xf, const CToken& modCon) {
  mDecalsBuilt = true;
  CDecalContextSceneNodeProxy* const decals = mgr.SceneManager()->DecalManager();
  if (decals == nullptr) {
    return;
  }
  const TLockedToken< NModConFormat::CModConData > data(modCon);
  const CObjectId& area = EntityGOC()->GetAreaAssetId();
  const uint count = data->mDecals.size();
  if (count != 0) {
    const bool active = IsReallyActive();
    mDecals.reserve(count);
    const CGuid* const materials = data->mDecalIds.data();
    for (const NModConFormat::CModConDecal& each : data->mDecals) {
      CTransform4f placed = xf * each.mTransform;
      const CVector3f halfSize = placed.ExtractAndRemoveAxisScale() * 0.5f;
      const uint decal = decals->AddDecal(SDecalDesc(placed, halfSize, gpResourceStore->GetStoreId(), area,
                                                     CObjectId(materials[each.x40_]),
                                                     CRelAngle::FromRadians(each.x44_), short(each.x48_), active));
      if (decal != uint(-1)) {
        mDecals.push_back(decal);
      }
    }
  }
}

bool CModConGOC::ShouldRender() const {
  return IsReallyActive() && mShouldRender;
}

COMPONENT_CONSTRUCT(CModConGOC)
COMPONENT_SIZE(CModConGOC)
