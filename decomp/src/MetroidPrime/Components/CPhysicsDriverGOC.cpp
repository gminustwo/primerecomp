#include "MetroidPrime/Components/CPhysicsDriverGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/IPhysicsGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPhysicsDriver.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_Applied = {0x123bce19};
static const NScriptMsg::EScriptLink skSL_Object = {0xfee45e4b};
static const NScriptMsg::EScriptLink skSL_MotionTarget = {0x3cc918e0};
static const EComponentInterfaceType skPhysicsInterface = EComponentInterfaceType(0xfbbdacd);

static inline CEntityGOC* EntityById(CStateManager& mgr, TUniqueId id) {
  CGameObjectComponent* component = mgr.ObjectManager().ComponentById(id);
  return component != nullptr ? component->EntityGOC() : nullptr;
}

COMPONENT_CASTS_SOURCE(CPhysicsDriverGOC, 0xa3b4fd2)

COMPONENT_TYPE_SOURCE(CPhysicsDriverGOC, 0xa3b4fd2)

COMPONENT_INTERFACE_SOURCE(CPhysicsDriverGOC, 0xa3b4fd2)

void CPhysicsDriverGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x3fab419a:
    OnAction_ApplyPhysicsMotion(mgr, msg);
    break;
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

void CPhysicsDriverGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CPhysicsDriverGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CPhysicsDriverGOC::CPhysicsDriverGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mMotion(IPhysicsDriverMotion::BuildFromScriptData(
      InterfaceOf< SLdrIPhysicsDriverMotion >(Properties< SLdrPhysicsDriver >().x8_))) {}

CPhysicsDriverGOC::~CPhysicsDriverGOC() {}

void CPhysicsDriverGOC::OnAction_ApplyPhysicsMotion(CStateManager& mgr, const CScriptMsg& msg) {
  if (mMotion.get() != nullptr) {
    if (CPhysicsObject* object = PhysicsObject(mgr, msg)) {
      mMotion->ApplyMotion(mgr, *object, *this, msg);
      QueueScriptMsgs(skSE_Applied, mgr);
    }
  }
}

CPhysicsObject* CPhysicsDriverGOC::PhysicsObject(CStateManager& mgr, const CScriptMsg& msg) const {
  CEntityGOC* entity = EntityById(mgr, FindLinkedObject(mgr.GetObjectManager(), skSL_Object));
  if (entity == nullptr) {
    entity = EntityById(mgr, msg.GetOriginator().mId);
  }
  if (entity != nullptr) {
    CGameObjectComponent* component = mgr.ObjectManager().ComponentById(
        entity->GetFirstComponentByInterfaceType(mgr.GetObjectManager(), skPhysicsInterface));
    if (component != nullptr && component->GetInterfaceType() == skPhysicsInterface) {
      return static_cast< IPhysicsGOC* >(component)->PhysicsObject(mgr);
    }
  }
  return nullptr;
}

CEntityGOC* CPhysicsDriverGOC::GetMotionTarget(CStateManager& mgr) const {
  return EntityById(mgr, FindLinkedObject(mgr.GetObjectManager(), skSL_MotionTarget));
}

COMPONENT_CONSTRUCT(CPhysicsDriverGOC)
COMPONENT_SIZE(CPhysicsDriverGOC)
