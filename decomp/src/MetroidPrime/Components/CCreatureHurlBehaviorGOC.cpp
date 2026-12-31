#include "MetroidPrime/Components/CCreatureHurlBehaviorGOC.hpp"

#include "MetroidPrime/CAnimCtrlState_Cycle.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureMovementGOC.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NJumpUtils.hpp"

COMPONENT_CASTS_SOURCE(CCreatureHurlBehaviorGOC, 0xcf272bd6)

CCreatureHurlBehaviorGOC::CCreatureHurlBehaviorGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mAnimationControllerId(kInvalidUniqueId)
, mCreatureMovementId(kInvalidUniqueId)
, mDynamicActorCollisionId(kInvalidUniqueId)
, mHurling(false) {}

CCreatureHurlBehaviorGOC::~CCreatureHurlBehaviorGOC() {}

COMPONENT_TYPE_SOURCE(CCreatureHurlBehaviorGOC, 0xcf272bd6)

void CCreatureHurlBehaviorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CCreatureHurlBehaviorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreatureHurlBehaviorGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

void CCreatureHurlBehaviorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreatureHurlBehaviorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  ICreatureComponentGOC::EntityLoaded(mgr, info);
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
  mCreatureMovementId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureMovement));
  mDynamicActorCollisionId =
      EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_DynamicActorCollision));
  if (mAnimationControllerId == kInvalidUniqueId || mCreatureMovementId == kInvalidUniqueId ||
      mDynamicActorCollisionId == kInvalidUniqueId) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, *EntityGOC(), kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureHurlBehaviorGOC::ConnectFSM},
                                  CFSMControllerGOC::EConnectFSMPriority(1));
  }
}

bool CCreatureHurlBehaviorGOC::CacheRequiredComponents() {
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
  mCreatureMovementId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureMovement));
  mDynamicActorCollisionId =
      EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_DynamicActorCollision));
  return mAnimationControllerId != kInvalidUniqueId && mCreatureMovementId != kInvalidUniqueId &&
         mDynamicActorCollisionId != kInvalidUniqueId;
}

void CCreatureHurlBehaviorGOC::ConnectFunctors(CStateManager& mgr) {
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, *EntityGOC(), kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureHurlBehaviorGOC::ConnectFSM},
                                  CFSMControllerGOC::EConnectFSMPriority(1));
  }
}

void CCreatureHurlBehaviorGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("Hurl_IsOnGround"), {this, &CCreatureHurlBehaviorGOC::IsOnGround}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMStateConnection states[] = {
      {FSM_NAME("Hurl"), {this, &CCreatureHurlBehaviorGOC::Hurl}},
  };
  machine.ConnectStates(states, sizeof(states) / sizeof(states[0]));
}

bool CCreatureHurlBehaviorGOC::IsOnGround(CStateManager& mgr, const CFSMProperties& properties) const {
  return NJumpUtils::IsOnGround(mgr, GetAnimationControllerGOC(mgr)->GetAnimationController());
}

void CCreatureHurlBehaviorGOC::Hurl(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt) {
  const CAnimationControllerGOC* const animation = GetAnimationControllerGOC(mgr);
  if (msg == kFSM_Deactivate) {
    mHurling = false;
  } else if (msg == kFSM_Update) {
    switch (animation->GetAnimationController().GetCycleState().GetState()) {
    case CAnimCtrlState_Cycle::kCS_Enter:
      const_cast< CCreatureMovementGOC* >(GetCreatureMovementGOC(mgr))->TransferAnimationVelocityToPhysics(mgr, dt);
      break;
    case CAnimCtrlState_Cycle::kCS_Cycle:
      const_cast< CDynamicActorCollisionGOC* >(GetPhysicsComponent(mgr))->ResetGravity(mgr);
      break;
    default:
      break;
    }
  } else if (msg == kFSM_Activate) {
    mHurling = true;
  }
  animation->GetProxy()->CycleAnimation(mgr, msg, properties, dt);
}

const CAnimationControllerGOC* CCreatureHurlBehaviorGOC::GetAnimationControllerGOC(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId));
}

const CCreatureMovementGOC* CCreatureHurlBehaviorGOC::GetCreatureMovementGOC(const CStateManager& mgr) const {
  return CCreatureMovementGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mCreatureMovementId));
}

const CDynamicActorCollisionGOC* CCreatureHurlBehaviorGOC::GetPhysicsComponent(const CStateManager& mgr) const {
  return CDynamicActorCollisionGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mDynamicActorCollisionId));
}

COMPONENT_CONSTRUCT(CCreatureHurlBehaviorGOC)
COMPONENT_SIZE(CCreatureHurlBehaviorGOC)
