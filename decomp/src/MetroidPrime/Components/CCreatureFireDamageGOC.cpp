#include "MetroidPrime/Components/CCreatureFireDamageGOC.hpp"

#include "Kyoto/Animation/CAnimPlaybackParms.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CAnimationController.hpp"
#include "MetroidPrime/CDamageInfo.hpp"
#include "MetroidPrime/CDamageOverTime.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureHealthGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CTakeDamageGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/NCreatureEffects.hpp"
#include "MetroidPrime/NDamageUtil.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureFireDamage.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/string.hpp"

static const int skBurningState = int(0xa7f88c5d); // the PAS database's state

COMPONENT_CASTS_SOURCE(CCreatureFireDamageGOC, 0x5904644c)

CCreatureFireDamageGOC::~CCreatureFireDamageGOC() {}

COMPONENT_TYPE_SOURCE(CCreatureFireDamageGOC, 0x5904644c)

void CCreatureFireDamageGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CCreatureFireDamageGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive());
}

void CCreatureFireDamageGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CCreatureFireDamageGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

// All but whether to stop burning.
inline void CCreatureFireDamageGOC::Clear() {
  mFireAmount = 0.f;
  mTime = 0.f;
  mOnFire = false;
  mShouldHitReact = false;
  mShouldStartBurning = false;
}

CCreatureFireDamageGOC::CCreatureFireDamageGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mThinkSlot(*this, &CCreatureFireDamageGOC::Think)
, mAnimationControllerId(kInvalidUniqueId)
, mTakeDamageId(kInvalidUniqueId)
, mCreatureHealthId(kInvalidUniqueId)
, mFireAmount(0.f)
, mTime(0.f)
, mOnFire(false)
, mShouldHitReact(false)
, mShouldStartBurning(false)
, mShouldStopBurning(false)
, mAnimation(-1)
, mEffect(-2) {}

void CCreatureFireDamageGOC::Think(CStateManager& mgr, float dt) {
  if (mOnFire) {
    mTime += dt;
    const_cast< CTakeDamageGOC* >(GetTakeDamageGOC(mgr))
        ->RefreshDamageOverTime(GetUniqueId(), rstl::optional_object< NDamageUtil::CDamageOverTime >());
  }
  const SLdrCreatureFireDamage& properties = Properties< SLdrCreatureFireDamage >();
  if (mFireAmount >= properties.mElementalShotInfo.x0_ && mTime <= properties.mBurnTime) {
    if (!mOnFire) {
      SetOnFire(mgr);
    }
  } else if (mOnFire) {
    DouseFire(mgr);
  }
}

bool CCreatureFireDamageGOC::CacheRequiredComponents() {
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
  mTakeDamageId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_TakeDamage));
  mCreatureHealthId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureHealth));
  return mAnimationControllerId != kInvalidUniqueId && mTakeDamageId != kInvalidUniqueId &&
         mCreatureHealthId != kInvalidUniqueId;
}

void CCreatureFireDamageGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  Clear();
  mShouldStopBurning = false;
}

void CCreatureFireDamageGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("Fire_IsOnFire"), {this, &CCreatureFireDamageGOC::IsOnFire}},
      {FSM_NAME("Fire_ShouldHitReact"), {this, &CCreatureFireDamageGOC::ShouldHitReact}},
      {FSM_NAME("Fire_ShouldStartBurning"), {this, &CCreatureFireDamageGOC::ShouldStartBurning}},
      {FSM_NAME("Fire_ShouldStopBurning"), {this, &CCreatureFireDamageGOC::ShouldStopBurning}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("Fire_StartBurning"), {this, &CCreatureFireDamageGOC::StartBurning}},
      {FSM_NAME("Fire_StopBurning"), {this, &CCreatureFireDamageGOC::StopBurning}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
  const SFSMStateConnection states[] = {
      {FSM_NAME("Fire_CatchFire"), {this, &CCreatureFireDamageGOC::CatchFire}},
  };
  machine.ConnectStates(states, sizeof(states) / sizeof(states[0]));
}

bool CCreatureFireDamageGOC::ShouldHitReact(CStateManager& mgr, const CFSMProperties& properties) const {
  return mShouldHitReact;
}

bool CCreatureFireDamageGOC::IsOnFire(CStateManager& mgr, const CFSMProperties& properties) const { return mOnFire; }

bool CCreatureFireDamageGOC::ShouldStartBurning(CStateManager& mgr, const CFSMProperties& properties) const {
  return mShouldStartBurning;
}

bool CCreatureFireDamageGOC::ShouldStopBurning(CStateManager& mgr, const CFSMProperties& properties) const {
  return mShouldStopBurning;
}

void CCreatureFireDamageGOC::StartBurning(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  const CPASAnimParmData parms(skBurningState);
  CChar& character = const_cast< CAnimationControllerGOC* >(GetAnimationControllerGOC(mgr))->AnimationController().GetChar();
  const int animation = character.FindFirstPASAnimation(parms, 100.f).second;
  if (animation != -1) {
    mAnimation = animation;
    character.PlayAnimation(CAnimPlaybackParms(uint(animation), true));
  }
  NCreature::StartEffect(mEffect, rstl::string_l("Burning"), character, false, nullptr);
  const SLdrCreatureFireDamage& fire = Properties< SLdrCreatureFireDamage >();
  const_cast< CTakeDamageGOC* >(GetTakeDamageGOC(mgr))
      ->AddDamageOverTime(mgr, NDamageUtil::CDamageOverTime(fire.mDamageOverTime, fire.x80_, CDataEnumValue::Invalid(),
                                                            GetUniqueId()));
  mShouldStartBurning = false;
}

void CCreatureFireDamageGOC::StopBurning(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  CChar& character = const_cast< CAnimationControllerGOC* >(GetAnimationControllerGOC(mgr))->AnimationController().GetChar();
  character.DelSecondaryAnimation(mAnimation, false, true);
  NCreature::StopEffect(mEffect, rstl::string_l("Burning"), character);
  mShouldStopBurning = false;
}

void CCreatureFireDamageGOC::CatchFire(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt) {
  if (msg == kFSM_Activate) {
    mShouldHitReact = false;
  }
  GetAnimationControllerGOC(mgr)->GetProxy()->OneShotAnimation(mgr, msg, properties, dt);
}

void CCreatureFireDamageGOC::HandleDamaged(CStateManager& mgr, const NDamageType::TDamageAmount& damage,
                                              float health, TUniqueId attacker, const CDamageInfo& info,
                                              TUniqueId originator) {
  static const float skNoDamage = 1.0e-5f;
  const SLdrElementalShotInfo& shot = Properties< SLdrCreatureFireDamage >().mElementalShotInfo;
  const float amount = damage[shot.mDamageType];
  if (__builtin_fabsf(amount) < skNoDamage) {
    if (!(__builtin_fabsf(damage[2]) < skNoDamage) || !(__builtin_fabsf(damage[3]) < skNoDamage)) {
      DouseFire(mgr);
    }
    return;
  }
  mFireAmount += amount;
  // Now and then one shot is enough.
  if (shot.x8_ > 0 && mgr.AreaManager()->CurrentArea()->Random().RangeI(1, 100) <= shot.x8_) {
    mFireAmount = CMath::FastMax(mFireAmount, Properties< SLdrCreatureFireDamage >().mElementalShotInfo.x0_);
  }
}

void CCreatureFireDamageGOC::SetOnFire(const CStateManager& mgr) {
  const CCreatureHealthGOC* const health = GetHealthGOC(mgr);
  mShouldStartBurning = mShouldHitReact = health->IsDying() ? false : !health->IsDead();
  mShouldStopBurning = false;
  mOnFire = true;
  mTime = 0.f;
}

const CCreatureHealthGOC* CCreatureFireDamageGOC::GetHealthGOC(const CStateManager& mgr) const {
  return CCreatureHealthGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mCreatureHealthId));
}

void CCreatureFireDamageGOC::DouseFire(const CStateManager& mgr) {
  mShouldStopBurning = true;
  Clear();
}

const CAnimationControllerGOC* CCreatureFireDamageGOC::GetAnimationControllerGOC(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId));
}

const CTakeDamageGOC* CCreatureFireDamageGOC::GetTakeDamageGOC(const CStateManager& mgr) const {
  return CTakeDamageGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTakeDamageId));
}

void CCreatureFireDamageGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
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

void CCreatureFireDamageGOC::ConnectFunctors(CStateManager& mgr) {
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureFireDamageGOC::Reset});
  }
  const_cast< CCreatureHealthGOC* >(GetHealthGOC(mgr))
      ->ConnectDamaged({this, &CCreatureFireDamageGOC::HandleDamaged});
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, *EntityGOC(), kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureFireDamageGOC::ConnectFSM},
                                  CFSMControllerGOC::EConnectFSMPriority(1));
  }
}

NGeneration::EResetResult CCreatureFireDamageGOC::ResetForGeneration(CStateManager& mgr,
                                                                        const NGeneration::SGenerateOptions& options) {
  if (!CacheRequiredComponents()) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  } else {
    Clear();
    mShouldStopBurning = false;
  }
  return NGeneration::EResetResult(0);
}

COMPONENT_CONSTRUCT(CCreatureFireDamageGOC)
COMPONENT_SIZE(CCreatureFireDamageGOC)
