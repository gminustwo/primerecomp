#include "MetroidPrime/Components/CCreatureWaitAtPositionBehaviorGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureNavigateBehaviorGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CWaypointGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NCreaturePasDefs.hpp"
#include "MetroidPrime/PathFinding/CPathFindNavigation.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureWaitAtPositionBehavior.hpp"

static const NScriptMsg::EScriptEvent skSE_ReachedPost = {0xdda8d2a1}; // guess

COMPONENT_CASTS_SOURCE(CCreatureWaitAtPositionBehaviorGOC, 0xa38743d1)

CCreatureWaitAtPositionBehaviorGOC::CCreatureWaitAtPositionBehaviorGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mAnimationControllerId(kInvalidUniqueId)
, mCreatureNavigateBehaviorId(kInvalidUniqueId)
, mPostId(kInvalidUniqueId)
, mWaiting(false) {}

CCreatureWaitAtPositionBehaviorGOC::~CCreatureWaitAtPositionBehaviorGOC() {}

COMPONENT_TYPE_SOURCE(CCreatureWaitAtPositionBehaviorGOC, 0xa38743d1)

void CCreatureWaitAtPositionBehaviorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x4c2744f2:
    OnAction_StopWaiting(mgr, msg);
    break;
  case 0xdf59c36e:
    OnAction_RequestWaitAtOriginator(mgr, msg);
    break;
  }
}

void CCreatureWaitAtPositionBehaviorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreatureWaitAtPositionBehaviorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreatureWaitAtPositionBehaviorGOC::OnAction_RequestWaitAtOriginator(CStateManager& mgr, const CScriptMsg& msg) {
  mPostId = msg.GetOriginator().mId;
}

void CCreatureWaitAtPositionBehaviorGOC::OnAction_StopWaiting(CStateManager& mgr, const CScriptMsg& msg) {
  mPostId = kInvalidUniqueId;
}

void CCreatureWaitAtPositionBehaviorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  ICreatureComponentGOC::EntityLoaded(mgr, info);
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
  mCreatureNavigateBehaviorId =
      EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureNavigateBehavior));
  if (mAnimationControllerId == kInvalidUniqueId || mCreatureNavigateBehaviorId == kInvalidUniqueId) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  ConnectFunctors(mgr);
}

bool CCreatureWaitAtPositionBehaviorGOC::SetupRequiredComponents(const CStateManager& mgr) {
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
  mCreatureNavigateBehaviorId =
      EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureNavigateBehavior));
  return mAnimationControllerId != kInvalidUniqueId && mCreatureNavigateBehaviorId != kInvalidUniqueId;
}

void CCreatureWaitAtPositionBehaviorGOC::ConnectFunctors(CStateManager& mgr) {
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureWaitAtPositionBehaviorGOC::Reset});
  }
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, *EntityGOC(), kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureWaitAtPositionBehaviorGOC::ConnectFSM},
                                  CFSMControllerGOC::EConnectFSMPriority(1));
  }
}

void CCreatureWaitAtPositionBehaviorGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  mPostId = kInvalidUniqueId;
  mWaiting = false;
}

void CCreatureWaitAtPositionBehaviorGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("WaitAtPosition_ShouldTakePosition"), {this, &CCreatureWaitAtPositionBehaviorGOC::ShouldTakePosition}},
      {FSM_NAME("WaitAtPosition_HasAssignedPost"), {this, &CCreatureWaitAtPositionBehaviorGOC::HasAssignedPost}},
      {FSM_NAME("WaitAtPosition_IsOnAssignedPost"), {this, &CCreatureWaitAtPositionBehaviorGOC::IsOnAssignedPost}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("WaitAtPosition_UpdateNavigationTarget"),
       {this, &CCreatureWaitAtPositionBehaviorGOC::UpdateNavigationTarget}},
      {FSM_NAME("WaitAtPosition_UpdateNavigationSpeed"),
       {this, &CCreatureWaitAtPositionBehaviorGOC::UpdateNavigationSpeed}},
      {FSM_NAME("WaitAtPosition_NotifyReachedPost"), {this, &CCreatureWaitAtPositionBehaviorGOC::NotifyReachedPost}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
  const SFSMSubFlowConnection subFlows[] = {
      {FSM_NAME("WaitAtPosition"), {this, &CCreatureWaitAtPositionBehaviorGOC::WaitAtPosition}},
  };
  machine.ConnectSubFlows(subFlows, sizeof(subFlows) / sizeof(subFlows[0]));
}

bool CCreatureWaitAtPositionBehaviorGOC::ShouldTakePosition(CStateManager& mgr,
                                                            const CFSMProperties& properties) const {
  return HasAssignedPost(mgr, properties) && !IsOnAssignedPost(mgr);
}

bool CCreatureWaitAtPositionBehaviorGOC::HasAssignedPost(CStateManager& mgr, const CFSMProperties& properties) const {
  const CEntityGOC* const post = GetPost(mgr);
  return post != nullptr && post->IsReallyActive();
}

bool CCreatureWaitAtPositionBehaviorGOC::IsOnAssignedPost(CStateManager& mgr, const CFSMProperties& properties) const {
  return IsOnAssignedPost(mgr);
}

bool CCreatureWaitAtPositionBehaviorGOC::IsOnAssignedPost(CStateManager& mgr) const {
  if (const CEntityGOC* const post = GetPost(mgr)) {
    const float radius = Properties< SLdrCreatureWaitAtPositionBehavior >().x10_;
    return (EntityGOC()->Placement().mTranslation - post->Placement().mTranslation).MagSquared() <= radius * radius;
  }
  return false;
}

void CCreatureWaitAtPositionBehaviorGOC::UpdateNavigationTarget(CStateManager& mgr, const CFSMProperties& properties,
                                                                float dt) {
  if (const CEntityGOC* const post = GetPost(mgr)) {
    CCreatureNavigateBehaviorGOC* const navigate =
        const_cast< CCreatureNavigateBehaviorGOC* >(GetNavigateBehavior(mgr));
    navigate->SetTargetPosition(post->EntityGOC()->Placement().mTranslation);
    navigate->SetDesiredDistance(0.f);
    navigate->SetLocomotionMode(mgr, CPathFindNavigation::ELocomotionMode(0));
  }
}

void CCreatureWaitAtPositionBehaviorGOC::UpdateNavigationSpeed(CStateManager& mgr, const CFSMProperties& fsmProperties,
                                                               float dt) {
  if (const CEntityGOC* const post = GetPost(mgr)) {
    const SLdrCreatureWaitAtPositionBehavior& properties = Properties< SLdrCreatureWaitAtPositionBehavior >();
    const float distance = (post->Placement().mTranslation - EntityGOC()->Placement().mTranslation).Magnitude();
    NCreaturePasDefs::ELocomotionAnimation speed = NCreaturePasDefs::ELocomotionAnimation(1);
    if (distance > properties.x8_) {
      speed = NCreaturePasDefs::ELocomotionAnimation(4);
    } else if (distance > properties.xc_) {
      speed = NCreaturePasDefs::ELocomotionAnimation(2);
    }
    CCreatureNavigateBehaviorGOC* const navigate =
        const_cast< CCreatureNavigateBehaviorGOC* >(GetNavigateBehavior(mgr));
    navigate->RestoreDefaultMaxSpeed(mgr);
    navigate->OverrideMaxSpeed(mgr, speed);
  }
}

void CCreatureWaitAtPositionBehaviorGOC::NotifyReachedPost(CStateManager& mgr, const CFSMProperties& properties,
                                                           float dt) {
  const CGameObjectComponent* const post = mgr.ObjectManager().ComponentById(mPostId);
  if (post != nullptr && post->EntityGOC() != nullptr) {
    if (CWaypointGOC* const waypoint = FindComponent< CWaypointGOC >(mgr, *post->EntityGOC(), kGOC_Waypoint)) {
      waypoint->NotifyArrived(mgr, GetUniqueId());
    }
  }
  QueueScriptMsgs(skSE_ReachedPost, mgr);
}

void CCreatureWaitAtPositionBehaviorGOC::WaitAtPosition(CStateManager& mgr, EFSMStateMsg msg,
                                                        const CFSMProperties& properties, float dt) {
  if (msg == kFSM_Activate) {
    mWaiting = true;
  } else if (msg == kFSM_Deactivate) {
    mWaiting = false;
  }
}

void CCreatureWaitAtPositionBehaviorGOC::RequestWaitAtOriginator(TUniqueId originator) {
  mPostId = originator;
}

void CCreatureWaitAtPositionBehaviorGOC::StopWaiting() {
  mPostId = kInvalidUniqueId;
}

const CCreatureNavigateBehaviorGOC*
CCreatureWaitAtPositionBehaviorGOC::GetNavigateBehavior(const CStateManager& mgr) const {
  return CCreatureNavigateBehaviorGOC::CastToConstPtr(
      mgr.GetObjectManager().GetComponentById(mCreatureNavigateBehaviorId));
}

const CAnimationControllerGOC*
CCreatureWaitAtPositionBehaviorGOC::GetAnimationControllerComponent(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId));
}

CAnimationControllerProxy*
CCreatureWaitAtPositionBehaviorGOC::GetAnimationControllerProxy(const CStateManager& mgr) const {
  return GetAnimationControllerComponent(mgr)->GetProxy();
}

inline const CEntityGOC* CCreatureWaitAtPositionBehaviorGOC::GetPost(const CStateManager& mgr) const {
  const CGameObjectComponent* const post = mgr.GetObjectManager().GetComponentById(mPostId);
  return post != nullptr ? post->EntityGOC() : nullptr;
}

COMPONENT_CONSTRUCT(CCreatureWaitAtPositionBehaviorGOC)
COMPONENT_SIZE(CCreatureWaitAtPositionBehaviorGOC)
