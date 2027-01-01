#include "MetroidPrime/Components/CCreatureAmbushBehaviorGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NActorTargeting.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureAmbushBehavior.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_Dormant = {0xfb5233e6};
static const NScriptMsg::EScriptEvent skSE_Watch = {0x40f9fe6f};
static const NScriptMsg::EScriptEvent skSE_Ambush = {0xd0ca8479};

COMPONENT_CASTS_SOURCE(CCreatureAmbushBehaviorGOC, 0x6b3cdb28)

CCreatureAmbushBehaviorGOC::CCreatureAmbushBehaviorGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mAnimationControllerId(kInvalidUniqueId)
, mCreatureTargetingId(kInvalidUniqueId)
, mForcedDormant(false)
, mForcedWatch(false)
, mForcedAmbush(false)
, mDormant(false) {}

CCreatureAmbushBehaviorGOC::~CCreatureAmbushBehaviorGOC() {}

COMPONENT_TYPE_SOURCE(CCreatureAmbushBehaviorGOC, 0x6b3cdb28)

void CCreatureAmbushBehaviorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x1d4eadcd:
    OnAction_ForceWatch(mgr, msg);
    break;
  case 0x3fb36694:
    OnAction_ForceDormant(mgr, msg);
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
  case 0xb6e77100:
    OnAction_ForceAmbush(mgr, msg);
    break;
  }
}

void CCreatureAmbushBehaviorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreatureAmbushBehaviorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreatureAmbushBehaviorGOC::OnAction_ForceDormant(CStateManager& mgr, const CScriptMsg& msg) {
  mForcedDormant = 1;
}

void CCreatureAmbushBehaviorGOC::OnAction_ForceWatch(CStateManager& mgr, const CScriptMsg& msg) {
  mForcedWatch = 1;
}

void CCreatureAmbushBehaviorGOC::OnAction_ForceAmbush(CStateManager& mgr, const CScriptMsg& msg) {
  mForcedAmbush = 1;
}

void CCreatureAmbushBehaviorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  ICreatureComponentGOC::EntityLoaded(mgr, info);
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
  mCreatureTargetingId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureTargeting));
  if (mAnimationControllerId == kInvalidUniqueId || mCreatureTargetingId == kInvalidUniqueId) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  ConnectFunctors(mgr);
}

bool CCreatureAmbushBehaviorGOC::CacheRequiredComponents() {
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
  mCreatureTargetingId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureTargeting));
  return mAnimationControllerId != kInvalidUniqueId && mCreatureTargetingId != kInvalidUniqueId;
}

void CCreatureAmbushBehaviorGOC::ConnectFunctors(CStateManager& mgr) {
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, *EntityGOC(), kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureAmbushBehaviorGOC::ConnectFSM},
                                  CFSMControllerGOC::EConnectFSMPriority(1));
  }
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureAmbushBehaviorGOC::Reset});
  }
}

void CCreatureAmbushBehaviorGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  ClearForced();
}

const CAnimationControllerGOC* CCreatureAmbushBehaviorGOC::GetAnimationControllerGOC(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId));
}

const CCreatureTargetingGOC* CCreatureAmbushBehaviorGOC::GetCreatureTargetingGOC(const CStateManager& mgr) const {
  return CCreatureTargetingGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mCreatureTargetingId));
}

void CCreatureAmbushBehaviorGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("Ambush_ShouldAmbush"), {this, &CCreatureAmbushBehaviorGOC::ShouldAmbush}},
      {FSM_NAME("Ambush_ShouldWatch"), {this, &CCreatureAmbushBehaviorGOC::ShouldWatch}},
      {FSM_NAME("Ambush_ShouldGoDormant"), {this, &CCreatureAmbushBehaviorGOC::ShouldGoDormant}},
      {FSM_NAME("Ambush_ForcedIntoBehavior"), {this, &CCreatureAmbushBehaviorGOC::ForcedIntoBehavior}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("Ambush_Update"), {this, &CCreatureAmbushBehaviorGOC::Update}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
  const SFSMStateConnection states[] = {
      {FSM_NAME("Ambush_Dormant"), {this, &CCreatureAmbushBehaviorGOC::Dormant}},
      {FSM_NAME("Ambush_Watch"), {this, &CCreatureAmbushBehaviorGOC::Watch}},
      {FSM_NAME("Ambush_Ambush"), {this, &CCreatureAmbushBehaviorGOC::Ambush}},
  };
  machine.ConnectStates(states, sizeof(states) / sizeof(states[0]));
  const SFSMSubFlowConnection subFlows[] = {
      {FSM_NAME("Ambush"), {this, &CCreatureAmbushBehaviorGOC::AmbushSubflow}},
  };
  machine.ConnectSubFlows(subFlows, sizeof(subFlows) / sizeof(subFlows[0]));
}

bool CCreatureAmbushBehaviorGOC::ShouldAmbush(CStateManager& mgr, const CFSMProperties& properties) const {
  if (mForcedAmbush) {
    return true;
  }
  return !mForcedDormant && !mForcedWatch &&
         NActorTargeting::IsTargetDistanceWithin(mgr, *GetCreatureTargetingGOC(mgr),
                                                 Properties< SLdrCreatureAmbushBehavior >().x8_);
}

bool CCreatureAmbushBehaviorGOC::ShouldWatch(CStateManager& mgr, const CFSMProperties& properties) const {
  if (mForcedWatch) {
    return true;
  }
  return !mForcedAmbush && !mForcedDormant &&
         NActorTargeting::IsTargetDistanceWithin(mgr, *GetCreatureTargetingGOC(mgr),
                                                 Properties< SLdrCreatureAmbushBehavior >().xc_);
}

bool CCreatureAmbushBehaviorGOC::ShouldGoDormant(CStateManager& mgr, const CFSMProperties& properties) const {
  if (mForcedDormant) {
    return true;
  }
  return !mForcedAmbush && !mForcedWatch &&
         !NActorTargeting::IsTargetDistanceWithin(mgr, *GetCreatureTargetingGOC(mgr),
                                                  Properties< SLdrCreatureAmbushBehavior >().x10_);
}

bool CCreatureAmbushBehaviorGOC::ForcedIntoBehavior(CStateManager& mgr, const CFSMProperties& properties) const {
  return mForcedAmbush || mForcedDormant || mForcedWatch;
}

void CCreatureAmbushBehaviorGOC::Update(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  if (mForcedDormant || mForcedWatch || mForcedAmbush) {
    if (!NActorTargeting::IsTargetDistanceWithin(mgr, *GetCreatureTargetingGOC(mgr),
                                                 Properties< SLdrCreatureAmbushBehavior >().x10_)) {
      ClearForced();
    }
  }
}

void CCreatureAmbushBehaviorGOC::Dormant(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties,
                                         float dt) {
  if (msg == kFSM_Deactivate) {
    mDormant = false;
  } else if (msg == kFSM_Activate) {
    mDormant = true;
    QueueScriptMsgs(skSE_Dormant, mgr);
  }
  GetAnimationControllerGOC(mgr)->GetProxy()->LoopingAnimation(mgr, msg, properties, dt);
}

void CCreatureAmbushBehaviorGOC::Watch(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties,
                                       float dt) {
  if (msg == kFSM_Activate) {
    QueueScriptMsgs(skSE_Watch, mgr);
  }
  GetAnimationControllerGOC(mgr)->GetProxy()->LoopingAnimation(mgr, msg, properties, dt);
}

void CCreatureAmbushBehaviorGOC::Ambush(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties,
                                        float dt) {
  if (msg == kFSM_Activate) {
    QueueScriptMsgs(skSE_Ambush, mgr);
  }
  GetAnimationControllerGOC(mgr)->GetProxy()->OneShotAnimation(mgr, msg, properties, dt);
}

void CCreatureAmbushBehaviorGOC::AmbushSubflow(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties,
                                               float dt) {
  if (msg == kFSM_Deactivate) {
    ClearForced();
  }
}

inline void CCreatureAmbushBehaviorGOC::ClearForced() {
  mForcedDormant = false;
  mForcedWatch = false;
  mForcedAmbush = false;
}

COMPONENT_CONSTRUCT(CCreatureAmbushBehaviorGOC)
COMPONENT_SIZE(CCreatureAmbushBehaviorGOC)
