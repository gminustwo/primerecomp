#include "MetroidPrime/Components/CCreatureScriptedAnimationBehaviorGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntActionPayload.hpp"

static const NScriptMsg::EScriptEvent skSE_ScriptedOneShotAnimationEnded = {0x415108e7}; // guess
enum { kNoAnimation = -1, kNumOneShotAnimations = 11 };

COMPONENT_CASTS_SOURCE(CCreatureScriptedAnimationBehaviorGOC, 0xabe969d)

CCreatureScriptedAnimationBehaviorGOC::CCreatureScriptedAnimationBehaviorGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mAnimationControllerId(kInvalidUniqueId)
, mOneShotAnimation(kNoAnimation) {}

CCreatureScriptedAnimationBehaviorGOC::~CCreatureScriptedAnimationBehaviorGOC() {}

COMPONENT_TYPE_SOURCE(CCreatureScriptedAnimationBehaviorGOC, 0xabe969d)

void CCreatureScriptedAnimationBehaviorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x51b100c:
    OnAction_PlayScriptedOneShotAnim(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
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

void CCreatureScriptedAnimationBehaviorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreatureScriptedAnimationBehaviorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreatureScriptedAnimationBehaviorGOC::OnAction_PlayScriptedOneShotAnim(CStateManager& mgr, const CScriptMsg& msg,
                                                                             const SLdrIntActionPayload& payload) {
  if (IsReallyActive() && payload.x8_ < kNumOneShotAnimations) {
    SetOneShotAnimation(NCreaturePasDefs::EScriptedOneShotAnimation(payload.x8_ + 1));
  }
}

void CCreatureScriptedAnimationBehaviorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  ICreatureComponentGOC::EntityLoaded(mgr, info);
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
  if (mAnimationControllerId == kInvalidUniqueId) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  ConnectFunctors(mgr);
}

bool CCreatureScriptedAnimationBehaviorGOC::SetupRequiredComponents(const CStateManager& mgr) {
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
  return mAnimationControllerId != kInvalidUniqueId;
}

void CCreatureScriptedAnimationBehaviorGOC::ConnectFunctors(CStateManager& mgr) {
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, *EntityGOC(), kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureScriptedAnimationBehaviorGOC::ConnectFSM},
                                  CFSMControllerGOC::EConnectFSMPriority(1));
  }
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureScriptedAnimationBehaviorGOC::Reset});
  }
}

void CCreatureScriptedAnimationBehaviorGOC::SetOneShotAnimation(NCreaturePasDefs::EScriptedOneShotAnimation animation) {
  if (mOneShotAnimation == kNoAnimation) {
    mOneShotAnimation = animation;
  }
}

void CCreatureScriptedAnimationBehaviorGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  ClearOneShotAnimation();
}

void CCreatureScriptedAnimationBehaviorGOC::ClearOneShotAnimation() {
  mOneShotAnimation = kNoAnimation;
}

void CCreatureScriptedAnimationBehaviorGOC::ScriptedOneShotAnimation(CStateManager& mgr, EFSMStateMsg msg,
                                                                     const CFSMProperties& properties, float dt) {
  if (msg == kFSM_Deactivate) {
    ClearOneShotAnimation();
    NCreatureUtils::QueueScriptMsgsAndNotify(skSE_ScriptedOneShotAnimationEnded, mgr, *this);
  }
  GetAnimationControllerProxy(mgr)->OneShotAnimation(mgr, msg, properties, dt);
}

void CCreatureScriptedAnimationBehaviorGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("ShouldPlayScriptedOneShotAnimation"),
       {this, &CCreatureScriptedAnimationBehaviorGOC::ShouldPlayScriptedOneShotAnimation}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("ClearScriptedOneShotAnimation"),
       {this, &CCreatureScriptedAnimationBehaviorGOC::ClearScriptedOneShotAnimation}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
  const SFSMStateConnection states[] = {
      {FSM_NAME("ScriptedOneShotAnimation"), {this, &CCreatureScriptedAnimationBehaviorGOC::ScriptedOneShotAnimation}},
  };
  machine.ConnectStates(states, sizeof(states) / sizeof(states[0]));
}

bool CCreatureScriptedAnimationBehaviorGOC::ShouldPlayScriptedOneShotAnimation(CStateManager& mgr,
                                                                               const CFSMProperties& properties) const {
  return mOneShotAnimation != kNoAnimation;
}

void CCreatureScriptedAnimationBehaviorGOC::ClearScriptedOneShotAnimation(CStateManager& mgr,
                                                                          const CFSMProperties& properties, float dt) {
  ClearOneShotAnimation();
}

const CAnimationControllerGOC*
CCreatureScriptedAnimationBehaviorGOC::GetAnimationControllerComponent(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId));
}

CAnimationControllerProxy*
CCreatureScriptedAnimationBehaviorGOC::GetAnimationControllerProxy(const CStateManager& mgr) const {
  return GetAnimationControllerComponent(mgr)->GetProxy();
}

COMPONENT_CONSTRUCT(CCreatureScriptedAnimationBehaviorGOC)
COMPONENT_SIZE(CCreatureScriptedAnimationBehaviorGOC)
