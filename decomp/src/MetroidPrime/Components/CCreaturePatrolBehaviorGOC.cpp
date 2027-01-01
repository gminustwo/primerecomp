#include "MetroidPrime/Components/CCreaturePatrolBehaviorGOC.hpp"

#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Components/CCreatureCollisionAvoidanceGOC.hpp"
#include "MetroidPrime/Components/CCreatureNavigateBehaviorGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CWaypointGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NCreatureUtils.hpp"
#include "MetroidPrime/NEntityPredicates.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "MetroidPrime/PathFinding/CPathFindNavigation.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreaturePatrolBehavior.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatrolSpeedActionPayload.hpp"

static inline const CEntityGOC* FindEntity(const CStateManager& mgr, TUniqueId id) {
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(id);
  return component != nullptr ? component->EntityGOC() : nullptr;
}
static const NScriptMsg::EScriptLink skSL_PatrolPath = {0xa1416d23};       // guess
static const NScriptMsg::EScriptEvent skSE_PatrolCompleted = {0x5dfb11ae}; // guess
static const NScriptMsg::EScriptEvent skSE_PatrolReversed = {0xa161c576};  // guess
static const NScriptMsg::EScriptEvent skSE_PatrolPaused = {0xebab03db};    // guess
static const NScriptMsg::EScriptEvent skSE_PatrolResumed = {0x6315915d};   // guess

COMPONENT_CASTS_SOURCE(CCreaturePatrolBehaviorGOC, 0xfc76d74c)

COMPONENT_TYPE_SOURCE(CCreaturePatrolBehaviorGOC, 0xfc76d74c)

void CCreaturePatrolBehaviorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x82a1d31:
    OnAction_EnablePatrol(mgr, msg);
    break;
  case 0x133f6b2c:
    OnAction_EnablePatrolPause(mgr, msg);
    break;
  case 0x1fd00e2f:
    OnAction_SetPatrolSpeed(mgr, msg, PayloadOf< SLdrPatrolSpeedActionPayload >(msg));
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
  case 0x7929f618:
    OnAction_DisablePatrolPause(mgr, msg);
    break;
  case 0xcaeb85d8:
    OnAction_ReversePatrol(mgr, msg);
    break;
  case 0xff1aa2b5:
    OnAction_DisablePatrol(mgr, msg);
    break;
  }
}

void CCreaturePatrolBehaviorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreaturePatrolBehaviorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreaturePatrolBehaviorGOC::OnAction_EnablePatrol(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mEnabled = 1;
  }
}

void CCreaturePatrolBehaviorGOC::OnAction_DisablePatrol(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mEnabled = 0;
  }
}

void CCreaturePatrolBehaviorGOC::OnAction_EnablePatrolPause(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mPauseEnabled = 1;
    mPaused = 0;
  }
}

void CCreaturePatrolBehaviorGOC::OnAction_DisablePatrolPause(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mPauseEnabled = 0;
    mPaused = 0;
  }
}

void CCreaturePatrolBehaviorGOC::OnAction_ReversePatrol(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    TryReversePatrolDirection(mgr, TUniqueId(msg.GetSender()));
  }
}

void CCreaturePatrolBehaviorGOC::OnAction_SetPatrolSpeed(CStateManager& mgr, const CScriptMsg& msg,
                                                         const SLdrPatrolSpeedActionPayload& payload) {
  if (IsReallyActive()) {
    SetPatrolSpeed(mgr, NCreaturePasDefs::ELocomotionAnimation(payload.mLocomotionAnimation));
  }
}

CCreaturePatrolBehaviorGOC::CCreaturePatrolBehaviorGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mTargeting(Properties< SLdrCreaturePatrolBehavior >().x8_, CWaypointTargeting::kEP_Reverse,
             CWaypointTargeting::kNW_Yes)
, mNavigateBehaviorId(kInvalidUniqueId)
, mPauseTimer(0.f)
, mPatrolSpeed(Properties< SLdrCreaturePatrolBehavior >().x10_)
, mPatrolSpeedAnimation(NCreaturePasDefs::ELocomotionAnimation(-1))
, mPatrolling(false)
, mEnabled(Properties< SLdrCreaturePatrolBehavior >().x2b_)
, mPauseEnabled(Properties< SLdrCreaturePatrolBehavior >().x2c_)
, mPaused(false) {}

CCreaturePatrolBehaviorGOC::~CCreaturePatrolBehaviorGOC() {}

void CCreaturePatrolBehaviorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (!SetupRequiredComponents(mgr)) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  ConnectFunctors(mgr);
  const SLdrCreaturePatrolBehavior& properties = Properties< SLdrCreaturePatrolBehavior >();
  mTargeting.Configure(GetEntityUniqueId(), kInvalidUniqueId,
                       CWaypointTargeting::EIgnoreHeightOffsetForArrival(properties.x28_));
  if (properties.x29_) {
    SetPatrolSpeed(mgr, NCreaturePasDefs::ELocomotionAnimation(properties.mLocomotionAnimation));
  }
}

bool CCreaturePatrolBehaviorGOC::SetupRequiredComponents(const CStateManager& mgr) {
  mNavigateBehaviorId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureNavigateBehavior));
  return mNavigateBehaviorId != kInvalidUniqueId;
}

void CCreaturePatrolBehaviorGOC::ConnectFunctors(CStateManager& mgr) {
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreaturePatrolBehaviorGOC::Reset});
  }
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, *EntityGOC(), kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreaturePatrolBehaviorGOC::ConnectFSM},
                                  CFSMControllerGOC::EConnectFSMPriority(1));
  }
  if (CCreatureCollisionAvoidanceGOC* const collisionAvoidance =
          FindComponent< CCreatureCollisionAvoidanceGOC >(mgr, *EntityGOC(), kGOC_CreatureCollisionAvoidance)) {
    collisionAvoidance->ConnectAllowCollisionAvoidance({this, &CCreaturePatrolBehaviorGOC::AllowCollisionAvoidance});
  }
}

void CCreaturePatrolBehaviorGOC::SetPatrolSpeed(CStateManager& mgr, NCreaturePasDefs::ELocomotionAnimation speed) {
  if (uint(speed) - 1 < 4) {
    mPatrolSpeedAnimation = speed;
  }
}

NGeneration::EResetResult CCreaturePatrolBehaviorGOC::ResetForGeneration(CStateManager& mgr,
                                                                         const NGeneration::SGenerateOptions& options) {
  if (SetupRequiredComponents(mgr)) {
    mTargeting.Configure(
        GetEntityUniqueId(), kInvalidUniqueId,
        CWaypointTargeting::EIgnoreHeightOffsetForArrival(Properties< SLdrCreaturePatrolBehavior >().x28_));
    Reset(mgr, NResetObject::SResetContext(0));
  } else {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
  return NGeneration::EResetResult(0);
}

void CCreaturePatrolBehaviorGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  const SLdrCreaturePatrolBehavior& properties = Properties< SLdrCreaturePatrolBehavior >();
  mTargeting.SetInitialTarget(kInvalidUniqueId);
  mTargeting.Reset();
  mEnabled = properties.x2b_;
  mPauseEnabled = properties.x2c_;
  mPaused = false;
  mPatrolling = false;
  mPauseTimer = 0.f;
  ResetPatrolSpeed();
  mUsedPaths.clear();
  CCreatureNavigateBehaviorGOC* const navigation =
      const_cast< CCreatureNavigateBehaviorGOC* >(GetNavigateBehavior(mgr));
  navigation->ConnectOverrideLocomotionFunctor(CCreatureNavigateBehaviorGOC::TOverrideLocomotionCallback());
  navigation->UpdateLocomotionStateOverrideFunctor(mgr);
  if (properties.x29_) {
    SetPatrolSpeed(mgr, NCreaturePasDefs::ELocomotionAnimation(properties.mLocomotionAnimation));
  }
}

void CCreaturePatrolBehaviorGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("Patrol_ShouldNavigateSurface"), {this, &CCreaturePatrolBehaviorGOC::ShouldNavigateSurface}},
      {FSM_NAME("Patrol_HasPath"), {this, &CCreaturePatrolBehaviorGOC::HasPath}},
      {FSM_NAME("Patrol_PathOver"), {this, &CCreaturePatrolBehaviorGOC::PathOver}},
      {FSM_NAME("Patrol_ReachedTarget"), {this, &CCreaturePatrolBehaviorGOC::ReachedTarget}},
      {FSM_NAME("Patrol_IsEnabled"), {this, &CCreaturePatrolBehaviorGOC::IsEnabled}},
      {FSM_NAME("Patrol_IsPaused"), {this, &CCreaturePatrolBehaviorGOC::IsPaused}},
      {FSM_NAME("Patrol_CanSwitchToNewPath"), {this, &CCreaturePatrolBehaviorGOC::CanSwitchToNewPath}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("Patrol_PickInitialPoint"), {this, &CCreaturePatrolBehaviorGOC::PickInitialPoint}},
      {FSM_NAME("Patrol_NavigateToTarget_SetTarget"),
       {this, &CCreaturePatrolBehaviorGOC::SetTargetForNavigateBehavior}},
      {FSM_NAME("Patrol_NavigateSurface_SetTarget"),
       {this, &CCreaturePatrolBehaviorGOC::SetTargetForNavigateSurfaceBehavior}},
      {FSM_NAME("Patrol_UpdateTarget"), {this, &CCreaturePatrolBehaviorGOC::UpdateTarget}},
      {FSM_NAME("Patrol_ClearReachedTarget"), {this, &CCreaturePatrolBehaviorGOC::ClearReachedTarget}},
      {FSM_NAME("Patrol_NotifyCompleted"), {this, &CCreaturePatrolBehaviorGOC::NotifyCompleted}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
  const SFSMSubFlowConnection subFlows[] = {
      {FSM_NAME("Patrol"), {this, &CCreaturePatrolBehaviorGOC::Patrol}},
  };
  machine.ConnectSubFlows(subFlows, sizeof(subFlows) / sizeof(subFlows[0]));
}

const bool CCreaturePatrolBehaviorGOC::AllowCollisionAvoidance(const CStateManager& mgr) const {
  if (!mPatrolling) {
    return true;
  }
  // Not while it is close to one of the two points it walks between.
  const float distance = Properties< SLdrCreaturePatrolBehavior >().x8_;
  const rstl::optional_object< CVector3f > target = GetCurrentPathPointPosition();
  const rstl::optional_object< CVector3f > previous = GetPreviousPathPointPosition(mgr);
  const CVector3f& position = EntityGOC()->Placement().mTranslation;
  if (target.valid() && (*target - position).MagSquared() <= distance * distance) {
    return false;
  }
  if (previous.valid() && (*previous - position).MagSquared() <= distance * distance) {
    return false;
  }
  return true;
}

bool CCreaturePatrolBehaviorGOC::ShouldNavigateSurface(CStateManager& mgr, const CFSMProperties& properties) const {
  return false;
}

bool CCreaturePatrolBehaviorGOC::HasPath(CStateManager& mgr, const CFSMProperties& properties) const {
  return HasPath(mgr);
}

bool CCreaturePatrolBehaviorGOC::HasPath(const CStateManager& mgr) const {
  return HasLinkedObject_if(mgr.GetObjectManager(), skSL_PatrolPath, NEntityUtils::CIsActiveEntityPredicate());
}

bool CCreaturePatrolBehaviorGOC::PathOver(CStateManager& mgr, const CFSMProperties& properties) const {
  return PathOver(mgr);
}

bool CCreaturePatrolBehaviorGOC::PathOver(const CStateManager& mgr) const {
  return mTargeting.PathOver(mgr);
}

bool CCreaturePatrolBehaviorGOC::ReachedTarget(CStateManager& mgr, const CFSMProperties& properties) const {
  return mTargeting.HasArrived();
}

bool CCreaturePatrolBehaviorGOC::IsEnabled(CStateManager& mgr, const CFSMProperties& properties) const {
  return mEnabled;
}

bool CCreaturePatrolBehaviorGOC::IsPaused(CStateManager& mgr, const CFSMProperties& properties) const {
  return mPaused;
}

bool CCreaturePatrolBehaviorGOC::CanSwitchToNewPath(CStateManager& mgr, const CFSMProperties& properties) const {
  rstl::vector< TUniqueId > points;
  FindLinkedPatrolPoints(mgr.GetObjectManager(), points);
  for (const TUniqueId id : points) {
    if (id != mTargeting.GetInitialTarget() && mUsedPaths.find(id) == mUsedPaths.end()) {
      return true;
    }
  }
  return false;
}

void CCreaturePatrolBehaviorGOC::PickInitialPoint(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  PickInitialPoint(mgr);
}

void CCreaturePatrolBehaviorGOC::PickInitialPoint(CStateManager& mgr) {
  rstl::vector< TUniqueId > points;
  mTargeting.SetInitialTarget(kInvalidUniqueId);
  mTargeting.Reset();
  mUsedPaths.clear();
  FindLinkedPatrolPoints(mgr.GetObjectManager(), points);
  if (!points.empty()) {
    for (const TUniqueId id : points) {
      mUsedPaths.insert(id);
    }
    const int index = mgr.GetScriptMsgsAllowed() ? EntityGOC()->GetArea()->Random().RangeI(0, points.size() - 1) : 0;
    const TUniqueId id = points[index];
    mTargeting.SetInitialTarget(id);
    mTargeting.SetTarget(id);
  }
  RestartPauseTimer(mgr);
}

void CCreaturePatrolBehaviorGOC::SetTargetForNavigateBehavior(CStateManager& mgr, const CFSMProperties& properties,
                                                              float dt) {
  SetTargetForNavigateBehavior(mgr);
}

void CCreaturePatrolBehaviorGOC::SetTargetForNavigateBehavior(CStateManager& mgr) {
  CCreatureNavigateBehaviorGOC* const navigation =
      const_cast< CCreatureNavigateBehaviorGOC* >(GetNavigateBehavior(mgr));
  const rstl::optional_object< CVector3f > target = GetCurrentPathPointPosition();
  if (target.valid()) {
    const SLdrCreaturePatrolBehavior& properties = Properties< SLdrCreaturePatrolBehavior >();
    navigation->SetLocomotionMode(mgr, CPathFindNavigation::ELocomotionMode(
                                           properties.x2a_ ? navigation->SupportsDirectionalLocomotion() : false));
    navigation->SetTargetPosition(*target);
    navigation->SetDesiredDistance(properties.x8_);
    if (mPatrolSpeedAnimation == NCreaturePasDefs::ELocomotionAnimation(-1)) {
      navigation->OverrideMaxSpeed(mgr, mPatrolSpeed);
    }
    navigation->RequestUpdatedPath(mgr);
  }
}

void CCreaturePatrolBehaviorGOC::SetTargetForNavigateSurfaceBehavior(CStateManager& mgr,
                                                                     const CFSMProperties& properties, float dt) {
  SetTargetForNavigateSurfaceBehavior(mgr);
}

void CCreaturePatrolBehaviorGOC::SetTargetForNavigateSurfaceBehavior(CStateManager& mgr) {}

void CCreaturePatrolBehaviorGOC::UpdateTarget(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  UpdateTarget(mgr);
}

void CCreaturePatrolBehaviorGOC::UpdateTarget(CStateManager& mgr) {
  const CTransform4f& xf = EntityGOC()->Placement().mTransform;
  mTargeting.UpdateTargetPoint(mgr);
  mTargeting.CheckForTargetArrival(mgr, xf);
}

void CCreaturePatrolBehaviorGOC::ClearReachedTarget(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  mTargeting.ClearArrived();
}

void CCreaturePatrolBehaviorGOC::NotifyCompleted(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  NCreatureUtils::QueueScriptMsgsAndNotify(skSE_PatrolCompleted, mgr, *this);
}

void CCreaturePatrolBehaviorGOC::Patrol(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties,
                                        float dt) {
  CCreatureNavigateBehaviorGOC* const navigation =
      const_cast< CCreatureNavigateBehaviorGOC* >(GetNavigateBehavior(mgr));
  switch (msg) {
  case kFSM_Activate:
    navigation->SetDesiredDistance(Properties< SLdrCreaturePatrolBehavior >().x8_);
    if (mPatrolSpeedAnimation == NCreaturePasDefs::ELocomotionAnimation(-1)) {
      navigation->OverrideMaxSpeed(mgr, mPatrolSpeed);
    } else if (Properties< SLdrCreaturePatrolBehavior >().x29_) {
      navigation->ConnectOverrideLocomotionFunctor({this, &CCreaturePatrolBehaviorGOC::OverrideLocoState});
      navigation->UpdateLocomotionStateOverrideFunctor(mgr);
    }
    mPatrolling = true;
    break;
  case kFSM_Update:
    PatrolPauseTimerUpdate(mgr, dt);
    if (mTargeting.GetTargetId() == kInvalidUniqueId) {
      navigation->ClearFacePosition();
    } else {
      navigation->SetFacePosition(mTargeting.GetTargetPoint());
    }
    break;
  case kFSM_Deactivate:
    navigation->SetDesiredDistance(0.f);
    navigation->RestoreDefaultMaxSpeed(mgr);
    navigation->ClearFacePosition();
    if (mPatrolSpeedAnimation != NCreaturePasDefs::ELocomotionAnimation(-1)) {
      navigation->ConnectOverrideLocomotionFunctor(CCreatureNavigateBehaviorGOC::TOverrideLocomotionCallback());
      navigation->UpdateLocomotionStateOverrideFunctor(mgr);
    }
    mPatrolling = false;
    break;
  }
}

void CCreaturePatrolBehaviorGOC::ResetPatrolSpeed() {
  mPatrolSpeed = Properties< SLdrCreaturePatrolBehavior >().x10_;
  mPatrolSpeedAnimation = NCreaturePasDefs::ELocomotionAnimation(-1);
}

void CCreaturePatrolBehaviorGOC::SetPatrolPauseEnabled(bool on) {
  mPauseEnabled = on;
  mPaused = 0;
}

void CCreaturePatrolBehaviorGOC::TryReversePatrolDirection(CStateManager& mgr, const TUniqueId& sender) {
  if (mPatrolling && CWaypointGOC::CastToPtr(mgr.ObjectManager().ComponentById(sender)) == nullptr) {
    if (mTargeting.ReverseDirection(mgr)) {
      UpdateTarget(mgr);
      SetTargetForNavigateBehavior(mgr);
      QueueScriptMsgs(skSE_PatrolReversed, mgr);
    }
  }
}

rstl::optional_object< CVector3f > CCreaturePatrolBehaviorGOC::GetCurrentPathPointPosition() const {
  if (mTargeting.GetTargetId() == kInvalidUniqueId) {
    return rstl::optional_object< CVector3f >();
  }
  return mTargeting.GetTargetPoint();
}

rstl::optional_object< CVector3f >
CCreaturePatrolBehaviorGOC::GetPreviousPathPointPosition(const CStateManager& mgr) const {
  if (mTargeting.GetPreviousTargetId() != kInvalidUniqueId) {
    if (const CEntityGOC* const point = FindEntity(mgr, mTargeting.GetPreviousTargetId())) {
      return point->Placement().mTranslation;
    }
  }
  return rstl::optional_object< CVector3f >();
}

void CCreaturePatrolBehaviorGOC::FindLinkedPatrolPoints(const CStateManagerObject& objects,
                                                        rstl::vector< TUniqueId >& points) const {
  FindLinkedObjects_if(objects, skSL_PatrolPath, NEntityUtils::CIsActiveEntityPredicate(), points);
}

void CCreaturePatrolBehaviorGOC::RestartPauseTimer(CStateManager& mgr) {
  const SLdrCreaturePatrolBehavior& properties = Properties< SLdrCreaturePatrolBehavior >();
  const float time = mPaused ? properties.x1c_ : properties.x14_;
  CGameArea& area = *EntityGOC()->GetArea();
  float variance = 0.f;
  if (mgr.GetScriptMsgsAllowed()) {
    variance = (mPaused ? properties.x20_ : properties.x18_) * area.Random().Float();
  }
  mPauseTimer = time + variance * area.Random().Float();
}

const CAnimCtrlState_Locomotion::ELocoState CCreaturePatrolBehaviorGOC::OverrideLocoState(const CStateManager& mgr,
                                                                                          const float dt) {
  switch (mPatrolSpeedAnimation) {
  case 2:
  case 3:
  case 4:
    return CAnimCtrlState_Locomotion::ELocoState(mPatrolSpeedAnimation);
  default:
    return CAnimCtrlState_Locomotion::ELocoState(1);
  }
}

void CCreaturePatrolBehaviorGOC::PatrolPauseTimerUpdate(CStateManager& mgr, float dt) {
  if (!mPauseEnabled) {
    return;
  }
  if (mPauseTimer > 0.f) {
    mPauseTimer -= dt;
    return;
  }
  if (mPaused) {
    const float chance = Properties< SLdrCreaturePatrolBehavior >().x24_;
    if (chance > 0.f &&
        (mgr.GetScriptMsgsAllowed() ? EntityGOC()->GetArea()->Random().Float() * 100.f : 0.f) <= chance) {
      TryReversePatrolDirection(mgr, kInvalidUniqueId);
    }
  }
  mPaused = !mPaused;
  QueueScriptMsgs(mPaused ? skSE_PatrolPaused : skSE_PatrolResumed, mgr);
  RestartPauseTimer(mgr);
}

const CCreatureNavigateBehaviorGOC* CCreaturePatrolBehaviorGOC::GetNavigateBehavior(const CStateManager& mgr) const {
  return CCreatureNavigateBehaviorGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mNavigateBehaviorId));
}

COMPONENT_CONSTRUCT(CCreaturePatrolBehaviorGOC)
COMPONENT_SIZE(CCreaturePatrolBehaviorGOC)
