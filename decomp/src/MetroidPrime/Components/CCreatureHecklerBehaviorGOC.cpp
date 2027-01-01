#include "MetroidPrime/Components/CCreatureHecklerBehaviorGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureHecklerBehavior.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntActionPayload.hpp"

static const NScriptMsg::EScriptEvent skSE_HecklerStarted = {0x69824e0d}; // guess
static const NScriptMsg::EScriptEvent skSE_HecklerEnded = {0x89c68050};   // guess
enum { kNoAnimation = -1, kNumHeckleAnimations = 6 };

COMPONENT_CASTS_SOURCE(CCreatureHecklerBehaviorGOC, 0x2e8a5117)

COMPONENT_TYPE_SOURCE(CCreatureHecklerBehaviorGOC, 0x2e8a5117)

void CCreatureHecklerBehaviorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0xb9739712:
    OnAction_SetScriptedHeckleAnimation(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
  case 0xbd2a9e0e:
    OnAction_PlayScriptedHeckleAnimation(mgr, msg);
    break;
  }
}

void CCreatureHecklerBehaviorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreatureHecklerBehaviorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreatureHecklerBehaviorGOC::OnAction_SetScriptedHeckleAnimation(CStateManager& mgr, const CScriptMsg& msg,
                                                                      const SLdrIntActionPayload& payload) {
  if (IsReallyActive() && payload.x8_ < kNumHeckleAnimations) {
    SetScriptedHeckleAnimation(NCreaturePasDefs::EScriptedHeckleAnimation(payload.x8_ + 1));
  }
}

void CCreatureHecklerBehaviorGOC::OnAction_PlayScriptedHeckleAnimation(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mScriptedRequested = 1;
  }
}

CCreatureHecklerBehaviorGOC::CCreatureHecklerBehaviorGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mAnimationControllerId(kInvalidUniqueId)
, mDelay(0.f)
, mScriptedAnimation(kNoAnimation)
, mHeckling(false)
, mScriptedRequested(false) {}

void CCreatureHecklerBehaviorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  ICreatureComponentGOC::EntityLoaded(mgr, info);
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
  if (mAnimationControllerId == kInvalidUniqueId) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  ConnectFunctors(mgr);
}

bool CCreatureHecklerBehaviorGOC::SetupRequiredComponents(const CStateManager& mgr) {
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
  return mAnimationControllerId != kInvalidUniqueId;
}

void CCreatureHecklerBehaviorGOC::ConnectFunctors(CStateManager& mgr) {
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureHecklerBehaviorGOC::Reset});
  }
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, *EntityGOC(), kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureHecklerBehaviorGOC::ConnectFSM},
                                  CFSMControllerGOC::EConnectFSMPriority(6));
  }
}

void CCreatureHecklerBehaviorGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  mDelay = 0.f;
  mScriptedAnimation = kNoAnimation;
  mScriptedRequested = false;
}

void CCreatureHecklerBehaviorGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("Heckler_ShouldHeckle"), {this, &CCreatureHecklerBehaviorGOC::ShouldHeckle}},
      {FSM_NAME("Heckler_ShouldScriptedHeckle"), {this, &CCreatureHecklerBehaviorGOC::ShouldScriptedHeckle}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("Heckler_ClearRequestedScriptedHeckle"),
       {this, &CCreatureHecklerBehaviorGOC::ClearRequestedScriptedHeckle}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
  const SFSMStateConnection states[] = {
      {FSM_NAME("Heckler_Heckle"), {this, &CCreatureHecklerBehaviorGOC::Heckle}},
  };
  machine.ConnectStates(states, sizeof(states) / sizeof(states[0]));
  const SFSMSubFlowConnection subFlows[] = {
      {FSM_NAME("Heckler"), {this, &CCreatureHecklerBehaviorGOC::Heckler}},
  };
  machine.ConnectSubFlows(subFlows, sizeof(subFlows) / sizeof(subFlows[0]));
}

NGeneration::EResetResult
CCreatureHecklerBehaviorGOC::ResetForGeneration(CStateManager& mgr, const NGeneration::SGenerateOptions& options) {
  if (!SetupRequiredComponents(mgr)) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return NGeneration::EResetResult(0);
  }
  mDelay = 0.f;
  mScriptedAnimation = kNoAnimation;
  mScriptedRequested = false;
  return NGeneration::EResetResult(0);
}

void CCreatureHecklerBehaviorGOC::SetScriptedHeckleAnimation(NCreaturePasDefs::EScriptedHeckleAnimation animation) {
  mScriptedAnimation = animation;
}

void CCreatureHecklerBehaviorGOC::RequestScriptedHeckle(CStateManager& mgr) {
  mScriptedRequested = 1;
}

bool CCreatureHecklerBehaviorGOC::ShouldHeckle(CStateManager& mgr, const CFSMProperties& properties) const {
  return mScriptedAnimation != kNoAnimation || mDelay <= 0.f;
}

bool CCreatureHecklerBehaviorGOC::ShouldScriptedHeckle(CStateManager& mgr, const CFSMProperties& properties) const {
  return mScriptedAnimation != kNoAnimation && mScriptedRequested;
}

void CCreatureHecklerBehaviorGOC::ClearRequestedScriptedHeckle(CStateManager& mgr, const CFSMProperties& properties,
                                                               float dt) {
  mScriptedRequested = 0;
}

void CCreatureHecklerBehaviorGOC::Heckle(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties,
                                         float dt) {
  if (msg == kFSM_Deactivate) {
    mHeckling = false;
  } else if (msg == kFSM_Activate) {
    mHeckling = true;
    ResetRandomDelay(mgr);
  }
  GetAnimationControllerProxy(mgr)->OneShotAnimation(mgr, msg, properties, dt);
}

void CCreatureHecklerBehaviorGOC::Heckler(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties,
                                          float dt) {
  if (msg == kFSM_Activate) {
    ResetRandomDelay(mgr);
    NCreatureUtils::QueueScriptMsgsAndNotify(skSE_HecklerStarted, mgr, *this);
  } else if (msg == kFSM_Update) {
    if (!mHeckling) {
      mDelay -= dt;
    }
  } else if (msg == kFSM_Deactivate) {
    NCreatureUtils::QueueScriptMsgsAndNotify(skSE_HecklerEnded, mgr, *this);
  }
}

void CCreatureHecklerBehaviorGOC::ResetRandomDelay(CStateManager& mgr) {
  const SLdrMinMaxDouble& delay = Properties< SLdrCreatureHecklerBehavior >().mMinMaxDouble;
  mDelay = EntityGOC()->GetArea()->Random().RangeF(delay.mMin, delay.mMax);
}

const CAnimationControllerGOC*
CCreatureHecklerBehaviorGOC::GetAnimationControllerComponent(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId));
}

CAnimationControllerProxy* CCreatureHecklerBehaviorGOC::GetAnimationControllerProxy(const CStateManager& mgr) const {
  return GetAnimationControllerComponent(mgr)->GetProxy();
}

COMPONENT_CONSTRUCT(CCreatureHecklerBehaviorGOC)
COMPONENT_SIZE(CCreatureHecklerBehaviorGOC)
