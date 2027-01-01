#include "MetroidPrime/Components/CCharacterPrimitivesCollisionGOC.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCharacterPrimitivesCollision.hpp"
#include "rstl/new.hpp"

COMPONENT_CASTS_SOURCE(CCharacterPrimitivesCollisionGOC, 0x591d8f55)

COMPONENT_TYPE_SOURCE(CCharacterPrimitivesCollisionGOC, 0x591d8f55)

void CCharacterPrimitivesCollisionGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  }
}

void CCharacterPrimitivesCollisionGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CCharacterPrimitivesCollisionGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CCharacterPrimitivesCollisionGOC::CCharacterPrimitivesCollisionGOC(SGOComponentInfo& info)
: IPhysicsGOC(info), mPhysicsObjectId(kInvalidPhysicsObjectId) {}

CCharacterPrimitivesCollisionGOC::~CCharacterPrimitivesCollisionGOC() {}

CCharacterPrimitivesCollisionGOC* CCharacterPrimitivesCollisionGOC::CreateGOC(CStateManager& mgr, CEntityGOC& entity) {
  const TUniqueId id = mgr.ObjectManager().AllocateUniqueId();
  rstl::auto_ptr< SGOComponentInstanceData > instance(NEW SGOComponentInstanceData());
  static const SLdrCharacterPrimitivesCollision skProperties;
  SGOComponentInfo info(id, entity.GetAreaAssetId(), SGOComponentInfo::kAOC_Yes, rstl::move(instance),
                        rstl::auto_ptr< const SGOComponentProperties >(&skProperties, false));
  CCharacterPrimitivesCollisionGOC* const added = NEW CCharacterPrimitivesCollisionGOC(info);
  if (added != nullptr) {
    mgr.ObjectManager().RegisterComponent(*added);
    entity.AddComponentRequest(mgr, *added);
  }
  return added;
}

NGeneration::EResetResult
CCharacterPrimitivesCollisionGOC::ResetForGeneration(CStateManager& mgr, const NGeneration::SGenerateOptions& options) {
  return NGeneration::EResetResult(0);
}

const CPhysicsObject* CCharacterPrimitivesCollisionGOC::GetPhysicsObject(const CStateManager& mgr) const {
  const CPhysicsWorld* const world = mgr.PhysicsWorld();
  return world->GetPhysicsObjectById(mPhysicsObjectId);
}

CPhysicsObject* CCharacterPrimitivesCollisionGOC::PhysicsObject(CStateManager& mgr) {
  return mgr.PhysicsWorld()->PhysicsObjectById(mPhysicsObjectId);
}

void CCharacterPrimitivesCollisionGOC::SendReciprocalCollidedWith(CStateManager& mgr, const CCollisionInfoList& list) {
  mCollidedWith.Send(mgr, *this, list);
}

rstl::single_ptr< ISlot > CCharacterPrimitivesCollisionGOC::AddCollidedWithCallback(
    TFunctorR< void, CStateManager&, CCharacterPrimitivesCollisionGOC&, const CCollisionInfoList& > callback) {
  return mCollidedWith.Connect(callback);
}

COMPONENT_CONSTRUCT(CCharacterPrimitivesCollisionGOC)
COMPONENT_SIZE(CCharacterPrimitivesCollisionGOC)
