#include "MetroidPrime/Components/CStaticCollisionGOC.hpp"

#include "Collision/CCollidableObject.hpp"
#include "Collision/CCollisionMaterial.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/TOptionalToken.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameGlobalObjects.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/ScriptLoader/SLdrStaticCollision.hpp"

COMPONENT_CASTS_SOURCE(CStaticCollisionGOC, 0x57153aa4)

CStaticCollisionGOC::CStaticCollisionGOC(SGOComponentInfo& info)
: IPhysicsGOC(info)
, mPhysicsObjectId(kInvalidPhysicsObjectId) {}

COMPONENT_TYPE_SOURCE(CStaticCollisionGOC, 0x57153aa4)

void CStaticCollisionGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

CStaticCollisionGOC::~CStaticCollisionGOC() {}

void CStaticCollisionGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  if (mPhysicsObjectId != kInvalidPhysicsObjectId) {
    mgr.PhysicsWorld()->DeletePhysicsObject(mPhysicsObjectId);
    mPhysicsObjectId = kInvalidPhysicsObjectId;
  }
}

void CStaticCollisionGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mTree = TOptionalToken< CAABoxCollisionTree >::GetObjLocked(*gpResourceStore, Properties< SLdrStaticCollision >().x8_, EntityGOC()->GetAreaAssetId());
  if (Properties< SLdrStaticCollision >().x8_ == CObjectId::Invalid() || !mTree.valid()) {
    return;
  }
  const CTransform4f& xf = EntityGOC()->Placement().mTransform;
  const bool active = IsReallyActive();
  CPhysicsWorld* const world = mgr.PhysicsWorld();
  CCollisionMaterial material = CCollisionMaterial::EmptyCollisionMaterial();
  material.AddFilters(0x10);
  const rstl::vector< CCollisionMaterial >& materials = (*mTree)->GetMaterialVector();
  if (!materials.empty()) {
    // What all of its triangles have.
    CCollisionMaterial common = CCollisionMaterial::FullCollisionMaterial();
    for (rstl::vector< CCollisionMaterial >::const_iterator it = materials.begin(); it != materials.end(); ++it) {
      common.IntersectWith(*it);
    }
    material.UnionWith(common);
  }
  mPhysicsObjectId = world->CreateStaticPhysicsObject(*mTree, material, xf, GetUniqueId(), EntityGOC()->GetAreaId());
  CStaticCollisionGOC::PhysicsObject(mgr)->State().SetActive(active);
  EntityGOC()->GetArea()->AccumulateStaticCollisionBounds((*mTree)->GetNode(0).GetBox().GetTransformedAABox(xf));
}

CPhysicsObject* CStaticCollisionGOC::PhysicsObject(CStateManager& mgr) { return mPhysicsObjectId != kInvalidPhysicsObjectId ? mgr.PhysicsWorld()->PhysicsObjectById(mPhysicsObjectId) : nullptr; }

const CPhysicsObject* CStaticCollisionGOC::GetPhysicsObject(const CStateManager& mgr) const { return mPhysicsObjectId != kInvalidPhysicsObjectId ? mgr.PhysicsWorld()->GetPhysicsObjectById(mPhysicsObjectId) : nullptr; }

void CStaticCollisionGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (mPhysicsObjectId != kInvalidPhysicsObjectId) {
    const bool active = IsReallyActive();
    if (CPhysicsObject* const object = mgr.PhysicsWorld()->PhysicsObjectById(mPhysicsObjectId)) {
      object->State().SetActive(active);
    }
  }
}

void CStaticCollisionGOC::SendReciprocalCollidedWith(CStateManager& mgr, const CCollisionInfoList& list) {}

COMPONENT_CONSTRUCT(CStaticCollisionGOC)
COMPONENT_SIZE(CStaticCollisionGOC)
