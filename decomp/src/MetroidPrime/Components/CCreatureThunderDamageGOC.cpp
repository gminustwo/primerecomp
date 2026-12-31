#include "MetroidPrime/Components/CCreatureThunderDamageGOC.hpp"

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/CDamageInfo.hpp"
#include "MetroidPrime/CDamageOverTime.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureHealthGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CTakeDamageGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/NDamageUtil.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureThunderDamage.hpp"
#include "rstl/optional_object.hpp"

COMPONENT_CASTS_SOURCE(CCreatureThunderDamageGOC, 0xd73ebb11)

CCreatureThunderDamageGOC::~CCreatureThunderDamageGOC() {}

COMPONENT_TYPE_SOURCE(CCreatureThunderDamageGOC, 0xd73ebb11)

void CCreatureThunderDamageGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CCreatureThunderDamageGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive());
}

void CCreatureThunderDamageGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CCreatureThunderDamageGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

CCreatureThunderDamageGOC::CCreatureThunderDamageGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mThinkSlot(*this, &CCreatureThunderDamageGOC::Think)
, mAnimationControllerId(kInvalidUniqueId)
, mTakeDamageId(kInvalidUniqueId)
, mCreatureHealthId(kInvalidUniqueId)
, mShockAmount(0.f)
, mTime(0.f)
, mShocking(false)
, mShouldHitReact(false)
, mStop(false) {}

void CCreatureThunderDamageGOC::Think(CStateManager& mgr, float dt) {
  if (mShocking) {
    mTime += dt;
  }
  const SLdrCreatureThunderDamage& properties = Properties< SLdrCreatureThunderDamage >();
  if (mShockAmount >= properties.mElementalShotInfo.x0_ && mTime <= properties.x84_) {
    if (!mShocking) {
      StartShocking(mgr);
    }
  } else if (mShocking) {
    StopShocking(mgr);
  }
}

bool CCreatureThunderDamageGOC::CacheRequiredComponents() {
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
  mTakeDamageId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_TakeDamage));
  mCreatureHealthId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureHealth));
  return mAnimationControllerId != kInvalidUniqueId && mTakeDamageId != kInvalidUniqueId &&
         mCreatureHealthId != kInvalidUniqueId;
}

void CCreatureThunderDamageGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  Clear();
}

void CCreatureThunderDamageGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("Thunder_ShouldHitReact"), {this, &CCreatureThunderDamageGOC::ShouldHitReact}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMStateConnection states[] = {
      {FSM_NAME("Thunder_Shocked"), {this, &CCreatureThunderDamageGOC::Shocked}},
  };
  machine.ConnectStates(states, sizeof(states) / sizeof(states[0]));
}

bool CCreatureThunderDamageGOC::ShouldHitReact(CStateManager& mgr, const CFSMProperties& properties) const {
  return mShouldHitReact;
}

void CCreatureThunderDamageGOC::Shocked(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& fsmProperties,
                                        float dt) {
  if (msg == kFSM_Deactivate) {
    Clear();
  } else if (msg == kFSM_Update) {
    const_cast< CTakeDamageGOC* >(GetTakeDamageGOC(mgr))
        ->RefreshDamageOverTime(GetUniqueId(), rstl::optional_object< NDamageUtil::CDamageOverTime >());
    if (mStop) {
      GetAnimationControllerGOC(mgr)->GetProxy()->BreakCycleLoop(mgr, fsmProperties, dt);
      mStop = false;
    }
  } else if (msg == kFSM_Activate) {
    mShouldHitReact = false;
    const SLdrCreatureThunderDamage& properties = Properties< SLdrCreatureThunderDamage >();
    const_cast< CTakeDamageGOC* >(GetTakeDamageGOC(mgr))
        ->AddDamageOverTime(mgr, NDamageUtil::CDamageOverTime(properties.mDamageOverTime, properties.x80_,
                                                              CDataEnumValue::Invalid(), GetUniqueId()));
  }
  GetAnimationControllerGOC(mgr)->GetProxy()->CycleAnimation(mgr, msg, fsmProperties, dt);
}

void CCreatureThunderDamageGOC::HandleDamaged(CStateManager& mgr, const NDamageType::TDamageAmount& damage,
                                              float health, TUniqueId attacker, const CDamageInfo& info,
                                              TUniqueId originator) {
  static const float skNoDamage = 1.0e-5f;
  const float amount = damage[Properties< SLdrCreatureThunderDamage >().mElementalShotInfo.mDamageType];
  if (__builtin_fabsf(amount) < skNoDamage) {
    if (!(__builtin_fabsf(damage[2]) < skNoDamage) || !(__builtin_fabsf(damage[1]) < skNoDamage)) {
      mShockAmount = 0.f;
    }
    return;
  }
  mShockAmount += amount;
}

void CCreatureThunderDamageGOC::StartShocking(const CStateManager& mgr) {
  const CCreatureHealthGOC* const health = GetHealthGOC(mgr);
  mShouldHitReact = mShocking = !health->IsDying() && !health->IsDead();
  mTime = 0.f;
  mStop = false;
}

const CCreatureHealthGOC* CCreatureThunderDamageGOC::GetHealthGOC(const CStateManager& mgr) const {
  return CCreatureHealthGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mCreatureHealthId));
}

void CCreatureThunderDamageGOC::StopShocking(const CStateManager& mgr) {
  mStop = 1;
}

const CAnimationControllerGOC* CCreatureThunderDamageGOC::GetAnimationControllerGOC(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId));
}

const CTakeDamageGOC* CCreatureThunderDamageGOC::GetTakeDamageGOC(const CStateManager& mgr) const {
  return CTakeDamageGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTakeDamageId));
}

void CCreatureThunderDamageGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  ICreatureComponentGOC::EntityLoaded(mgr, info);
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
  mTakeDamageId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_TakeDamage));
  mCreatureHealthId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureHealth));
  if (mAnimationControllerId == kInvalidUniqueId || mTakeDamageId == kInvalidUniqueId ||
      mCreatureHealthId == kInvalidUniqueId) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  ConnectFunctors(mgr);
}

void CCreatureThunderDamageGOC::ConnectFunctors(CStateManager& mgr) {
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureThunderDamageGOC::Reset});
  }
  const_cast< CCreatureHealthGOC* >(GetHealthGOC(mgr))
      ->ConnectDamaged({this, &CCreatureThunderDamageGOC::HandleDamaged});
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, *EntityGOC(), kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureThunderDamageGOC::ConnectFSM},
                                  CFSMControllerGOC::EConnectFSMPriority(1));
  }
}

NGeneration::EResetResult CCreatureThunderDamageGOC::ResetForGeneration(CStateManager& mgr,
                                                                        const NGeneration::SGenerateOptions& options) {
  if (!CacheRequiredComponents()) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  } else {
    Clear();
  }
  return NGeneration::EResetResult(0);
}

inline void CCreatureThunderDamageGOC::Clear() {
  mShocking = false;
  mShouldHitReact = false;
  mStop = false;
  mShockAmount = 0.f;
  mTime = 0.f;
}

COMPONENT_CONSTRUCT(CCreatureThunderDamageGOC)
COMPONENT_SIZE(CCreatureThunderDamageGOC)
