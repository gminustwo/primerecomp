#include "MetroidPrime/Components/CCreatureTurnBehaviorGOC.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/CAnimationController.hpp"
#include "MetroidPrime/CAnimationControllerProxy.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NActorTargeting.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureTurnBehavior.hpp"
#include "float.h"
#include "rstl/reserve_more.hpp"

static const float skTimeToFaceTarget = 0.3f;
static const float skMinTurnTime = 0.25f;
static const float skCosAbortTurnAngle = 0.70710677f; // 45 degrees

COMPONENT_CASTS_SOURCE(CCreatureTurnBehaviorGOC, 0x8bb84eb1)

COMPONENT_TYPE_SOURCE(CCreatureTurnBehaviorGOC, 0x8bb84eb1)

void CCreatureTurnBehaviorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CCreatureTurnBehaviorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mAfterThinkSlot.SetActive(IsReallyActive());
}

void CCreatureTurnBehaviorGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->AfterThink().Connect(mAfterThinkSlot);
  mAfterThinkSlot.SetActive(IsReallyActive());
}

void CCreatureTurnBehaviorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mAfterThinkSlot.Disconnect();
}

CCreatureTurnBehaviorGOC::CCreatureTurnBehaviorGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mAfterThinkSlot(*this, &CCreatureTurnBehaviorGOC::AfterThink)
, mAnimationControllerId(kInvalidUniqueId)
, mTargetingId(kInvalidUniqueId)
, mIsTurning(false)
, mTimeSinceTurn(FLT_MAX)
, mLastTurnAngle(0.f) {}

void CCreatureTurnBehaviorGOC::AfterThink(CStateManager& mgr, float dt) {
  if (!mIsTurning) {
    mTimeSinceTurn += dt;
  }
}

CCreatureTurnBehaviorGOC::~CCreatureTurnBehaviorGOC() {}

void CCreatureTurnBehaviorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (!CacheRequiredComponents()) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  mTurnState.Configure(*const_cast< CAnimationControllerGOC* >(GetAnimationControllerGOC(mgr)));
  ConnectFunctors(mgr);
}

bool CCreatureTurnBehaviorGOC::CacheRequiredComponents() {
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
  mTargetingId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureTargeting));
  return mAnimationControllerId != kInvalidUniqueId && mTargetingId != kInvalidUniqueId;
}

void CCreatureTurnBehaviorGOC::ConnectFunctors(CStateManager& mgr) {
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureTurnBehaviorGOC::Reset});
  }
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, *EntityGOC(), kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureTurnBehaviorGOC::ConnectFSM},
                                  CFSMControllerGOC::EConnectFSMPriority(1));
  }
}

NGeneration::EResetResult CCreatureTurnBehaviorGOC::ResetForGeneration(CStateManager& mgr,
                                                                       const NGeneration::SGenerateOptions& options) {
  if (CacheRequiredComponents()) {
    mTurnState.ResetForGeneration(*const_cast< CAnimationControllerGOC* >(GetAnimationControllerGOC(mgr)));
    Reset(mgr, NResetObject::SResetContext(0));
  } else {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
  return NGeneration::EResetResult(0);
}

void CCreatureTurnBehaviorGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  mTurnState.Reset();
  mIsTurning = false;
  mTimeSinceTurn = FLT_MAX;
  mLastTurnAngle = 0.f;
}

void CCreatureTurnBehaviorGOC::ConnectStartedTurn(const TStartedTurnCallback& callback) {
  rstl::reserve_more(mStartedTurn, 1);
  mStartedTurn.push_back(callback);
}

void CCreatureTurnBehaviorGOC::PushGetDesiredFaceDirOverrideFunctor(const TGetDesiredFaceDirCallback& callback) {
  mGetDesiredFaceDirOverrides.reserve_by_double_for_push_back_if_overflowed();
  mGetDesiredFaceDirOverrides.push_back(callback);
}

void CCreatureTurnBehaviorGOC::PopGetDesiredFaceDirOverrideFunctor(const TGetDesiredFaceDirCallback& callback) {
  mGetDesiredFaceDirOverrides.pop_back();
}

void CCreatureTurnBehaviorGOC::PushGetTurnThresholdOverrideFunctor(const TGetTurnThresholdCallback& callback) {
  mGetTurnThresholdOverrides.reserve_by_double_for_push_back_if_overflowed();
  mGetTurnThresholdOverrides.push_back(callback);
}

void CCreatureTurnBehaviorGOC::PopGetTurnThresholdOverrideFunctor(const TGetTurnThresholdCallback& callback) {
  mGetTurnThresholdOverrides.pop_back();
}

void CCreatureTurnBehaviorGOC::ConnectAllowTurnFunctor(const TAllowTurnFunctorCallback& callback) {
  rstl::reserve_more(mAllowTurn, 1);
  mAllowTurn.push_back(callback);
}

const CAnimationControllerGOC* CCreatureTurnBehaviorGOC::GetAnimationControllerGOC(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId));
}

const CCreatureTargetingGOC* CCreatureTurnBehaviorGOC::GetTargetingGOC(const CStateManager& mgr) const {
  return CCreatureTargetingGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTargetingId));
}

void CCreatureTurnBehaviorGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMStateConnection states[] = {
      {FSM_NAME("Turn_Turn"), {this, &CCreatureTurnBehaviorGOC::Turn}},
  };
  machine.ConnectStates(states, sizeof(states) / sizeof(states[0]));
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("Turn_ShouldTurn"), {this, &CCreatureTurnBehaviorGOC::ShouldTurn}},
      {FSM_NAME("Turn_ShouldAbortTurn"), {this, &CCreatureTurnBehaviorGOC::ShouldAbortTurn}},
      {FSM_NAME("Turn_IsTurning"), {this, &CCreatureTurnBehaviorGOC::IsTurning}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
}

void CCreatureTurnBehaviorGOC::Turn(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt) {
  switch (msg) {
  case kFSM_Activate: {
    mIsTurning = true;
    mTimeSinceTurn = 0.f;
    rstl::optional_object< CVector3f > direction = GetDesiredFaceDir(mgr, skTimeToFaceTarget);
    if (!direction.valid()) {
      const CTransform4f& xf = EntityGOC()->Placement().mTransform;
      direction = CVector3f(xf.Get(0, 2), 0.f, xf.Get(2, 2)).AsNormalizedOrZero();
    }
    mTurnState.SetupTurn(*direction);
    mLastTurnAngle = mTurnState.GetTurnAngle(mgr, mTurnState.GetDirection());
    for (const TFunctorR< void, CStateManager& >& callback : mStartedTurn) {
      callback(mgr);
    }
    break;
  }
  case kFSM_Deactivate:
    mIsTurning = false;
    break;
  default:
    break;
  }
  mTurnState.Turn(mgr, msg, properties, dt);
}

bool CCreatureTurnBehaviorGOC::ShouldTurn(CStateManager& mgr, const CFSMProperties& properties) const {
  if (!AllowTurn(mgr)) {
    return false;
  }
  const CRelAngle threshold = GetTurnThreshold(mgr);
  if (close_enough(threshold.AsRadians(), 0.f)) {
    return false;
  }
  return __builtin_fabsf(CalculateTurnAngle(mgr, skTimeToFaceTarget)) >= threshold.AsRadians();
}

bool CCreatureTurnBehaviorGOC::ShouldAbortTurn(CStateManager& mgr, const CFSMProperties& properties) const {
  const CFiniteStateMachineInstance& machine =
      GetAnimationControllerGOC(mgr)->GetProxy()->GetController().GetStateMachineInstance();
  if (machine.GetTime() <= skMinTurnTime) {
    return false;
  }
  const float time = CMath::NeonMax(skTimeToFaceTarget - machine.GetTime(), 0.f);
  const rstl::optional_object< CVector3f > direction = GetDesiredFaceDir(mgr, time);
  return direction.valid() &&
         !CVector3f::IsAngleBetweenLessThanUsingCos(mTurnState.GetDirection(), *direction, skCosAbortTurnAngle);
}

bool CCreatureTurnBehaviorGOC::IsTurning(CStateManager& mgr, const CFSMProperties& properties) const {
  return mIsTurning;
}

const rstl::optional_object< CVector3f > CCreatureTurnBehaviorGOC::GetDesiredFaceDir(const CStateManager& mgr,
                                                                                     const float dt) const {
  if (!mGetDesiredFaceDirOverrides.empty()) {
    return mGetDesiredFaceDirOverrides.back()(mgr, dt);
  }
  const CCreatureTargetingGOC* const targeting = GetTargetingGOC(mgr);
  if (targeting->HasTargetEntityGOC(mgr)) {
    return NActorTargeting::GetDesiredFaceTargetDir(mgr, *targeting, dt);
  }
  const CTransform4f& xf = EntityGOC()->Placement().mTransform;
  return CVector3f(xf.Get(0, 2), 0.f, xf.Get(2, 2)).AsNormalizedOrZero();
}

const CRelAngle CCreatureTurnBehaviorGOC::GetTurnThreshold(const CStateManager& mgr) const {
  if (!mGetTurnThresholdOverrides.empty()) {
    return mGetTurnThresholdOverrides.back()(mgr);
  }
  return CRelAngle::FromDegrees(Properties< SLdrCreatureTurnBehavior >().x8_);
}

bool CCreatureTurnBehaviorGOC::AllowTurn(const CStateManager& mgr) const {
  for (const TFunctorR< const bool, const CStateManager& >& callback : mAllowTurn) {
    if (!callback(mgr)) {
      return false;
    }
  }
  return true;
}

float CCreatureTurnBehaviorGOC::CalculateTurnAngle(const CStateManager& mgr, float dt) const {
  const rstl::optional_object< CVector3f > direction = GetDesiredFaceDir(mgr, dt);
  return direction.valid() ? mTurnState.GetTurnAngle(mgr, *direction) : 0.f;
}

COMPONENT_CONSTRUCT(CCreatureTurnBehaviorGOC)
COMPONENT_SIZE(CCreatureTurnBehaviorGOC)
