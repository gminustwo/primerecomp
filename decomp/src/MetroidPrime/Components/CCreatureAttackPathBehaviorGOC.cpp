#include "MetroidPrime/Components/CCreatureAttackPathBehaviorGOC.hpp"

#include <float.h>

#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCreatureNavigateBehaviorGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/NCreatureConditionUtils.hpp"
#include "MetroidPrime/NCreaturePasDefs.hpp"
#include "MetroidPrime/NCreatureUtils.hpp"
#include "MetroidPrime/NEntityPredicates.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "MetroidPrime/NPlayerUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureAttackPathBehavior.hpp"

static const NScriptMsg::EScriptLink skSL_AttackPath = {0x87b3491a};           // guess
static const NScriptMsg::EScriptEvent skSE_AttackPathStarted = {0xc13e163d};   // guess
static const NScriptMsg::EScriptEvent skSE_AttackPathEnded = {0xcdcc0828};     // guess
static const NScriptMsg::EScriptEvent skSE_AttackPathCompleted = {0x1e29b916}; // guess

COMPONENT_CASTS_SOURCE(CCreatureAttackPathBehaviorGOC, 0xf3133cdf)

COMPONENT_TYPE_SOURCE(CCreatureAttackPathBehaviorGOC, 0xf3133cdf)

void CCreatureAttackPathBehaviorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CCreatureAttackPathBehaviorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreatureAttackPathBehaviorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CCreatureAttackPathBehaviorGOC::CCreatureAttackPathBehaviorGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mEarlyExitCondition(ICreatureCondition::BuildFromScriptData(
      rstl::static_pointer_cast< SLdrICreatureCondition >(Properties< SLdrCreatureAttackPathBehavior >().x8_)))
, mWaypoints(Properties< SLdrCreatureAttackPathBehavior >().x18_, CWaypointTargeting::kEP_Stop,
             CWaypointTargeting::kNW_Yes)
, mCreatureNavigateBehaviorId(kInvalidUniqueId)
, mAttacking(false)
, mPreviouslyEntered(false) {}

CCreatureAttackPathBehaviorGOC::~CCreatureAttackPathBehaviorGOC() {}

void CCreatureAttackPathBehaviorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (!SetupRequiredComponents(mgr)) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  ConnectFunctors(mgr);
  mWaypoints.Configure(
      GetEntityUniqueId(), kInvalidUniqueId,
      CWaypointTargeting::EIgnoreHeightOffsetForArrival(Properties< SLdrCreatureAttackPathBehavior >().x20_));
}

bool CCreatureAttackPathBehaviorGOC::SetupRequiredComponents(const CStateManager& mgr) {
  mCreatureNavigateBehaviorId =
      EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureNavigateBehavior));
  return mCreatureNavigateBehaviorId != kInvalidUniqueId;
}

void CCreatureAttackPathBehaviorGOC::ConnectFunctors(CStateManager& mgr) {
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, *EntityGOC(), kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureAttackPathBehaviorGOC::ConnectFSM},
                                  CFSMControllerGOC::EConnectFSMPriority(1));
  }
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureAttackPathBehaviorGOC::Reset});
  }
}

NGeneration::EResetResult
CCreatureAttackPathBehaviorGOC::ResetForGeneration(CStateManager& mgr, const NGeneration::SGenerateOptions& options) {
  if (!SetupRequiredComponents(mgr)) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  } else {
    mWaypoints.Configure(
        GetEntityUniqueId(), kInvalidUniqueId,
        CWaypointTargeting::EIgnoreHeightOffsetForArrival(Properties< SLdrCreatureAttackPathBehavior >().x20_));
    mWaypoints.SetInitialTarget(kInvalidUniqueId);
    mWaypoints.Reset();
    mAttacking = false;
    mPreviouslyEntered = false;
  }
  return NGeneration::EResetResult(0);
}

void CCreatureAttackPathBehaviorGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  mWaypoints.SetInitialTarget(kInvalidUniqueId);
  mWaypoints.Reset();
  mAttacking = false;
  mPreviouslyEntered = false;
}

void CCreatureAttackPathBehaviorGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("AttackPath_HasPath"), {this, &CCreatureAttackPathBehaviorGOC::HasPath}},
      {FSM_NAME("AttackPath_PathOver"), {this, &CCreatureAttackPathBehaviorGOC::PathOver}},
      {FSM_NAME("AttackPath_ReachedTarget"), {this, &CCreatureAttackPathBehaviorGOC::ReachedTarget}},
      {FSM_NAME("AttackPath_ShouldEarlyExit"), {this, &CCreatureAttackPathBehaviorGOC::ShouldEarlyExit}},
      {FSM_NAME("AttackPath_PreviouslyEntered"), {this, &CCreatureAttackPathBehaviorGOC::PreviouslyEntered}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("AttackPath_PickInitialPoint"), {this, &CCreatureAttackPathBehaviorGOC::PickInitialPoint}},
      {FSM_NAME("AttackPath_Navigate_SetTarget"),
       {this, &CCreatureAttackPathBehaviorGOC::SetTargetForNavigateBehavior}},
      {FSM_NAME("AttackPath_UpdateTarget"), {this, &CCreatureAttackPathBehaviorGOC::UpdateTarget}},
      {FSM_NAME("AttackPath_ClearReachedTarget"), {this, &CCreatureAttackPathBehaviorGOC::ClearReachedTarget}},
      {FSM_NAME("AttackPath_NotifyCompleted"), {this, &CCreatureAttackPathBehaviorGOC::NotifyCompleted}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
  const SFSMSubFlowConnection subFlows[] = {
      {FSM_NAME("AttackPath"), {this, &CCreatureAttackPathBehaviorGOC::AttackPath}},
  };
  machine.ConnectSubFlows(subFlows, sizeof(subFlows) / sizeof(subFlows[0]));
}

bool CCreatureAttackPathBehaviorGOC::HasPath(CStateManager& mgr, const CFSMProperties& properties) const {
  return HasLinkedObject_if(mgr.GetObjectManager(), skSL_AttackPath, NEntityUtils::CIsActiveEntityPredicate());
}

bool CCreatureAttackPathBehaviorGOC::PathOver(CStateManager& mgr, const CFSMProperties& properties) const {
  return mWaypoints.PathOver(mgr);
}

bool CCreatureAttackPathBehaviorGOC::ReachedTarget(CStateManager& mgr, const CFSMProperties& properties) const {
  return mWaypoints.HasArrived();
}

bool CCreatureAttackPathBehaviorGOC::ShouldEarlyExit(CStateManager& mgr, const CFSMProperties& properties) const {
  if (Properties< SLdrCreatureAttackPathBehavior >().x21_ && mEarlyExitCondition.get() != nullptr && mAttacking) {
    return NCreatureConditionUtils::CheckCreatureCondition(mgr, *mEarlyExitCondition, *EntityGOC(),
                                                           rstl::optional_object< CTransform4f >(),
                                                           rstl::optional_object< CTransform4f >());
  }
  return false;
}

bool CCreatureAttackPathBehaviorGOC::PreviouslyEntered(CStateManager& mgr, const CFSMProperties& properties) const {
  return mPreviouslyEntered;
}

void CCreatureAttackPathBehaviorGOC::PickInitialPoint(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  const rstl::optional_object< CVector3f > position = NPlayerUtils::GetPlayerPosition(mgr);
  if (position.valid()) {
    PickInitialPoint(mgr, *position);
  }
}

void CCreatureAttackPathBehaviorGOC::SetTargetForNavigateBehavior(CStateManager& mgr, const CFSMProperties& properties,
                                                                  float dt) {
  const rstl::optional_object< CVector3f > target = GetCurrentPathPointPosition();
  if (target.valid()) {
    CCreatureNavigateBehaviorGOC* const navigate =
        const_cast< CCreatureNavigateBehaviorGOC* >(GetNavigateBehavior(mgr));
    navigate->SetTargetPosition(*target);
    navigate->SetDesiredDistance(Properties< SLdrCreatureAttackPathBehavior >().x18_);
    navigate->OverrideMaxSpeed(mgr, NCreaturePasDefs::ELocomotionAnimation(
                                        Properties< SLdrCreatureAttackPathBehavior >().mLocomotionAnimation));
    navigate->RequestUpdatedPath(mgr);
  }
}

void CCreatureAttackPathBehaviorGOC::UpdateTarget(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  const CTransform4f& xf = EntityGOC()->Placement().mTransform;
  mWaypoints.UpdateTargetPoint(mgr);
  mWaypoints.CheckForTargetArrival(mgr, xf);
}

void CCreatureAttackPathBehaviorGOC::ClearReachedTarget(CStateManager& mgr, const CFSMProperties& properties,
                                                        float dt) {
  mWaypoints.ClearArrived();
}

void CCreatureAttackPathBehaviorGOC::NotifyCompleted(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  NCreatureUtils::QueueScriptMsgsAndNotify(skSE_AttackPathCompleted, mgr, *this);
}

void CCreatureAttackPathBehaviorGOC::AttackPath(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties,
                                                float dt) {
  CCreatureNavigateBehaviorGOC* const navigate = const_cast< CCreatureNavigateBehaviorGOC* >(GetNavigateBehavior(mgr));
  if (msg == kFSM_Activate) {
    mAttacking = true;
    mPreviouslyEntered = true;
    navigate->SetDesiredDistance(Properties< SLdrCreatureAttackPathBehavior >().x18_);
    navigate->OverrideMaxSpeed(mgr, NCreaturePasDefs::ELocomotionAnimation(
                                        Properties< SLdrCreatureAttackPathBehavior >().mLocomotionAnimation));
    QueueScriptMsgs(skSE_AttackPathStarted, mgr);
  } else if (msg == kFSM_Update) {
    const rstl::optional_object< CVector3f > target = GetCurrentPathPointPosition();
    if (target.valid()) {
      navigate->SetFacePosition(*target);
    } else {
      navigate->ClearFacePosition();
    }
  } else if (msg == kFSM_Deactivate) {
    navigate->SetDesiredDistance(0.f);
    navigate->RestoreDefaultMaxSpeed(mgr);
    navigate->ClearFacePosition();
    mAttacking = false;
    QueueScriptMsgs(skSE_AttackPathEnded, mgr);
  }
}

rstl::optional_object< CVector3f > CCreatureAttackPathBehaviorGOC::GetCurrentPathPointPosition() const {
  if (mWaypoints.GetTargetId() == kInvalidUniqueId) {
    return rstl::optional_object< CVector3f >();
  }
  return mWaypoints.GetTargetPoint();
}

const CCreatureNavigateBehaviorGOC*
CCreatureAttackPathBehaviorGOC::GetNavigateBehavior(const CStateManager& mgr) const {
  return CCreatureNavigateBehaviorGOC::CastToConstPtr(
      mgr.GetObjectManager().GetComponentById(mCreatureNavigateBehaviorId));
}

COMPONENT_CONSTRUCT(CCreatureAttackPathBehaviorGOC)
COMPONENT_SIZE(CCreatureAttackPathBehaviorGOC)

bool CCreatureAttackPathBehaviorGOC::HasAttackPath(const CStateManagerObject& objects) const {
  return HasLinkedObject_if(objects, skSL_AttackPath, NEntityUtils::CIsActiveEntityPredicate());
}

void CCreatureAttackPathBehaviorGOC::FindLinkedAttackPathPoints(const CStateManagerObject& objects, rstl::vector< TUniqueId >& out) const {
  FindLinkedObjects_if(objects, skSL_AttackPath, NEntityUtils::CIsActiveEntityPredicate(), out);
}

// How far a point is from a place, squared.
static inline float DistanceTo(const CStateManagerObject& objects, TUniqueId id, const CVector3f& position) {
  const CGameObjectComponent* const point = objects.GetComponentById(id);
  if (point == nullptr || point->EntityGOC() == nullptr) {
    return FLT_MAX;
  }
  return (point->EntityGOC()->Placement().mTranslation - position).MagSquared();
}

void CCreatureAttackPathBehaviorGOC::PickInitialPoint(CStateManager& mgr, CVector3f position) {
  rstl::vector< TUniqueId > points;
  FindLinkedAttackPathPoints(mgr.GetObjectManager(), points);
  if (points.empty()) {
    return;
  }
  TUniqueId closest = points.front();
  if (points.size() > 1) {
    float distance = DistanceTo(mgr.GetObjectManager(), closest, position);
    for (auto it = points.begin() + 1; it != points.end(); ++it) {
      const float other = DistanceTo(mgr.GetObjectManager(), *it, position);
      if (other < distance) {
        distance = other;
        closest = *it;
      }
    }
  }
  mWaypoints.SetInitialTarget(closest);
  mWaypoints.SetTarget(closest);
}
