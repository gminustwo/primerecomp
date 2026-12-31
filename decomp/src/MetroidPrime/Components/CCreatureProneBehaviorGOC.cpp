#include "MetroidPrime/Components/CCreatureProneBehaviorGOC.hpp"

#include "MetroidPrime/CDamageInfo.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureArmorGOC.hpp"
#include "MetroidPrime/Components/CCreatureHealthGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureProneBehavior.hpp"

COMPONENT_CASTS_SOURCE(CCreatureProneBehaviorGOC, 0xd36b0797)

CCreatureProneBehaviorGOC::CCreatureProneBehaviorGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mAnimationControllerId(kInvalidUniqueId)
, mTime(0.f) {}

COMPONENT_TYPE_SOURCE(CCreatureProneBehaviorGOC, 0xd36b0797)

void CCreatureProneBehaviorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CCreatureProneBehaviorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreatureProneBehaviorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreatureProneBehaviorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  ICreatureComponentGOC::EntityLoaded(mgr, info);
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
  if (mAnimationControllerId == kInvalidUniqueId) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  ConnectCreatureFunctors(mgr);
}

bool CCreatureProneBehaviorGOC::CacheRequiredComponentIds() {
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
  return mAnimationControllerId != kInvalidUniqueId;
}

void CCreatureProneBehaviorGOC::ConnectCreatureFunctors(CStateManager& mgr) {
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureProneBehaviorGOC::Reset});
  }
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, *EntityGOC(), kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureProneBehaviorGOC::ConnectFSM},
                                  CFSMControllerGOC::EConnectFSMPriority(1));
  }
  if (CCreatureArmorGOC* const armor = FindComponent< CCreatureArmorGOC >(mgr, *EntityGOC(), kGOC_CreatureArmor)) {
    armor->ConnectArmorDamaged({this, &CCreatureProneBehaviorGOC::HandleArmorDamaged});
  }
  if (CCreatureHealthGOC* const health = FindComponent< CCreatureHealthGOC >(mgr, *EntityGOC(), kGOC_CreatureHealth)) {
    health->ConnectDamaged({this, &CCreatureProneBehaviorGOC::HandleDamaged});
  }
}

void CCreatureProneBehaviorGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  mTime = 0;
}

void CCreatureProneBehaviorGOC::Prone(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties,
                                      float dt) {
  if (msg == kFSM_Deactivate) {
    mDuration.clear();
  } else if (msg == kFSM_Update) {
    mTime += dt;
  } else if (msg == kFSM_Activate) {
    if (!mDuration.valid()) {
      mDuration = Properties< SLdrCreatureProneBehavior >().x8_;
    }
    mTime = 0.f;
  }
  GetAnimationControllerGOC(mgr)->GetProxy()->CycleAnimation(mgr, msg, properties, dt);
}

bool CCreatureProneBehaviorGOC::FinishedProne(CStateManager& mgr, const CFSMProperties& properties) const {
  return mDuration.valid() && mTime >= *mDuration;
}

void CCreatureProneBehaviorGOC::HandleArmorDamaged(CStateManager& mgr, const NDamageType::TDamageAmount& damage,
                                                   float armor, TUniqueId attacker, const CDamageInfo& info,
                                                   TUniqueId originator) {
  if (armor <= 0.f && Properties< SLdrCreatureProneBehavior >().x10_) {
    SetDuration(info.GetProneDuration());
  }
}

void CCreatureProneBehaviorGOC::SetDuration(float duration) {
  mDuration = duration;
  const SLdrCreatureProneBehavior& properties = Properties< SLdrCreatureProneBehavior >();
  if (properties.x11_ && duration > properties.xc_) {
    mDuration = properties.xc_;
  }
}

void CCreatureProneBehaviorGOC::HandleDamaged(CStateManager& mgr, const NDamageType::TDamageAmount& damage,
                                              float health, TUniqueId attacker, const CDamageInfo& info,
                                              TUniqueId originator) {
  if (health > 0.f && Properties< SLdrCreatureProneBehavior >().x10_) {
    SetDuration(info.GetProneDuration());
  }
}

const CAnimationControllerGOC* CCreatureProneBehaviorGOC::GetAnimationControllerGOC(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId));
}

void CCreatureProneBehaviorGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("Prone_HasProne"), {this, &CCreatureProneBehaviorGOC::HasProne}},
      {FSM_NAME("Prone_FinishedProne"), {this, &CCreatureProneBehaviorGOC::FinishedProne}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMStateConnection states[] = {
      {FSM_NAME("Prone"), {this, &CCreatureProneBehaviorGOC::Prone}},
  };
  machine.ConnectStates(states, sizeof(states) / sizeof(states[0]));
}

bool CCreatureProneBehaviorGOC::HasProne(CStateManager& mgr, const CFSMProperties& properties) const {
  return true;
}

COMPONENT_CONSTRUCT(CCreatureProneBehaviorGOC)
COMPONENT_SIZE(CCreatureProneBehaviorGOC)
