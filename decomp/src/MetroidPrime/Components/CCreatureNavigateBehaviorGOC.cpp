#include "MetroidPrime/Components/CCreatureNavigateBehaviorGOC.hpp"

#include "Kyoto/Animation/CAnimGraph.hpp"
#include "Kyoto/Animation/CAnimPlaybackParms.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCoordsNoScale.hpp"
#include "Kyoto/Animation/CPASAnimParm.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CPASAnimState.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Animation/CharacterCommon.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastSqrt.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CAnimationController.hpp"
#include "MetroidPrime/CAnimationControllerProxy.hpp"
#include "MetroidPrime/CAnimationMovementHandler.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureCollisionAvoidanceGOC.hpp"
#include "MetroidPrime/Components/CCreatureMovementGOC.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/Components/CCreatureTurnBehaviorGOC.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CPathFindGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CSteeringGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFSMParameterData.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithDataEnumValue.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithIntegerData.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithPASEnum.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithReal32Data.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorPASOneShot.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithDataEnumValue.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithPASEnum.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NActorTargeting.hpp"
#include "MetroidPrime/NCreature.hpp"
#include "MetroidPrime/NCreatureNavigate.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "MetroidPrime/NProjectile.hpp"
#include "MetroidPrime/PathFinding/CPFArea.hpp"
#include "MetroidPrime/PathFinding/CPFAreaLink.hpp"
#include "MetroidPrime/PathFinding/CPFAreaManager.hpp"
#include "MetroidPrime/PathFinding/CPFRegion.hpp"
#include "MetroidPrime/PathFinding/CPathPoint.hpp"
#include "MetroidPrime/PathFinding/NPathFindPoint.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonNavigationData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureNavigateBehavior.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLocomotionAnimationPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPathFind.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"
#include "rstl/reserve_more.hpp"

static const int skAnimState_Locomotion = 0xf54a9779;
static const int skAnimState_DirectionalLocomotion = 0xc52f2a4c;
static const int skAnimState_ActiveTurn = 0x2f582746;
static const int skAnimState_SkidTurn = 0x163762fc;
static const int skAnimState_Approach = 0x51b08df0;
static const int skAnimState_DirectionalApproach = 0xe7dee56b;
static const float skTolerance = 0.0001f;
static const float skSamePlaceSquared = 0.09f;
static const float skMinReverseAngle = 167.5f;
static const float skMinStraightCosine = 0.99619484f; // 5 degrees

static inline float Degrees(const float radians) {
  return radians * 0.15915494f * 360.f;
}

static inline CPASAnimParmData TurnParameters(const int side, const float angle, const int speed) {
  return CPASAnimParmData(skAnimState_SkidTurn, CPASAnimParm::FromEnum(side), CPASAnimParm::FromReal32(angle),
                          CPASAnimParm::FromEnum(speed));
}

static inline CVector3f FacingOf(const CTransform4f& xf) {
  return CVector3f(xf.Get(0, 2), xf.Get(1, 2), xf.Get(2, 2));
}
static inline CVector3f PlaceOf(const CTransform4f& xf) {
  return CVector3f(xf.Get(0, 3), xf.Get(1, 3), xf.Get(2, 3));
}
static inline CVector3f SideOf(const CTransform4f& xf) {
  return CVector3f(xf.Get(0, 0), xf.Get(1, 0), xf.Get(2, 0));
}

// How far the animation has to turn further than it does, as a factor.
static inline bool TurnOf(const CTransform4f& xf, const CCoordsNoScale& movement, const float wanted, float& degrees) {
  const CVector3f facing = FacingOf(xf);
  const CQuaternion turned = CQuaternion::Multiply(CQuaternion::FromMatrix(xf), movement.GetRotation());
  const CVector3f after = turned.Transform(CVector3f::skForwardVector);
  float angle = CVector3f::GetAngleDiff(facing, after);
  if (!(wanted >= 0.f)) {
    angle = -angle;
  }
  degrees = angle * 57.295776f;
  return !close_enough(degrees, 0.f);
}

inline bool CCreatureNavigateBehaviorGOC::MovesByAnimation(const CStateManager& mgr) const {
  return Properties< SLdrCreatureNavigateBehavior >().x40_ || GetPathfindingComponent(mgr)->GetSearch()->IsInAir();
}

inline void CCreatureNavigateBehaviorGOC::ReleaseRequest(CStateManager& mgr,
                                                         rstl::optional_object< CAITaskRequest >& request) {
  if (request.valid()) {
    mgr.GameInstanceState()->AITaskMgr(mgr).CancelRequest(*request);
  }
  request.clear();
}
inline void CCreatureNavigateBehaviorGOC::UpdateSteeringMaxSpeed(CStateManager& mgr) {
  if (mActive) {
    CSteeringGOC* const steering = GetSteeringComponent(mgr);
    const float speed = Logic().GetMaxSpeed(mgr);
    const SLdrCommonNavigationData& data = Logic().GetCommonData();
    steering->SetMaxSpeed(mgr, speed * (data.x32_ ? data.x24_ + 1.f : 1.f));
  }
}

static inline const CPFArea& AreaOf(const CPathFindPointSearch& search) {
  return *search.Areas().AreaById(search.GetAreaIndex());
}

inline bool CCreatureNavigateBehaviorGOC::LoadLogics(CStateManager& mgr) {
  for (const rstl::rc_ptr< ICreatureNavigationLogic >& logic : mLogics) {
    if (logic && !logic->EntityLoaded(mgr, GetUniqueId())) {
      return false;
    }
  }
  return true;
}

static inline int OneShotAnimationOf(CStateManager& mgr, const CAnimationController& controller,
                                     const CFSMProperties& properties) {
  const SLdrFSMEditorPASOneShot* const data = SLdrFSMEditorPASOneShot::GetProperties(properties);
  return data != nullptr ? controller.ResolveAnimationId(mgr, data->mParameters).second : -1;
}

// Whether something has changed on the rest of its way. The game takes the link's id for the area's.
static inline bool IsPathBlocked(CStateManager& mgr, const CPathFindSearch& search) {
  const CPathFindSearch::TPoints& points = search.GetWayPoints();
  for (int i = search.GetCurrentWayPoint(); i < points.size(); ++i) {
    const CPathPoint& point = points[i];
    const CPFRegion* const region = point.GetRegion();
    if (region != nullptr && (region->HasChildren() ||
                              region->HasAnyObstruction(search.GetObstructions(), search.GetObstructionEntities()))) {
      return true;
    }
    if (point.GetLinkArea() != -1) {
      const CPFArea* const area = mgr.AreaManager()->PathFindAreaManager().GetAreaById(point.GetLink());
      const CPFAreaLink* const link = area != nullptr ? area->GetAreaLinkById(point.GetLink()) : nullptr;
      if (link == nullptr || link->GetX42()) {
        return true;
      }
    }
  }
  return false;
}

COMPONENT_CASTS_SOURCE(CCreatureNavigateBehaviorGOC, 0x228a335d)

COMPONENT_TYPE_SOURCE(CCreatureNavigateBehaviorGOC, 0x228a335d)

void CCreatureNavigateBehaviorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x34711800:
    OnAction_UseNavigationLogic(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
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
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x777e430f:
    OnAction_OverrideMaxSpeedAnim(mgr, msg, PayloadOf< SLdrLocomotionAnimationPayload >(msg));
    break;
  case 0xc454f075:
    OnAction_OverrideMaxSpeed(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 0xe147eb54:
    OnAction_RestoreDefaultMaxSpeed(mgr, msg);
    break;
  }
}

void CCreatureNavigateBehaviorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive());
}

void CCreatureNavigateBehaviorGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

CAnimationControllerGOC* CCreatureNavigateBehaviorGOC::GetAnimationControllerComponent(const CStateManager& mgr) const {
  return const_cast< CAnimationControllerGOC* >(
      CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId)));
}

CSteeringGOC* CCreatureNavigateBehaviorGOC::GetSteeringComponent(const CStateManager& mgr) const {
  return const_cast< CSteeringGOC* >(
      CSteeringGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mSteeringId)));
}

CPathFindGOC* CCreatureNavigateBehaviorGOC::GetPathfindingComponent(const CStateManager& mgr) const {
  return const_cast< CPathFindGOC* >(
      CPathFindGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPathFindId)));
}

CDynamicActorCollisionGOC* CCreatureNavigateBehaviorGOC::GetPhysicsComponent(const CStateManager& mgr) const {
  return const_cast< CDynamicActorCollisionGOC* >(
      CDynamicActorCollisionGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPhysicsId)));
}

CCreatureTurnBehaviorGOC* CCreatureNavigateBehaviorGOC::GetTurnBehavior(const CStateManager& mgr) const {
  return const_cast< CCreatureTurnBehaviorGOC* >(
      CCreatureTurnBehaviorGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTurnBehaviorId)));
}

CAnimationControllerProxy* CCreatureNavigateBehaviorGOC::GetAnimationControllerProxy(const CStateManager& mgr) const {
  return GetAnimationControllerComponent(mgr)->GetProxy();
}

void CCreatureNavigateBehaviorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  if (CPathFindGOC* const pathFind = CPathFindGOC::CastToPtr(mgr.ObjectManager().ComponentById(mPathFindId))) {
    pathFind->GetSearch()->SetObstructionTarget(kInvalidUniqueId);
    mNavigation.ShutDown(*pathFind);
  }
  ReleaseRequest(mgr, mPathRequest);
  ReleaseRequest(mgr, mScriptedPathRequest);
  mPathFindDeletingConnection.reset(nullptr);
}

void CCreatureNavigateBehaviorGOC::OnAction_OverrideMaxSpeed(CStateManager& mgr, const CScriptMsg& msg,
                                                             const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    OverrideMaxSpeed(mgr, payload.mValue);
  }
}

void CCreatureNavigateBehaviorGOC::OnAction_OverrideMaxSpeedAnim(CStateManager& mgr, const CScriptMsg& msg,
                                                                 const SLdrLocomotionAnimationPayload& payload) {
  if (IsReallyActive()) {
    OverrideMaxSpeed(mgr, NCreaturePasDefs::ELocomotionAnimation(payload.mLocomotionAnimation));
  }
}

void CCreatureNavigateBehaviorGOC::OnAction_RestoreDefaultMaxSpeed(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    RestoreDefaultMaxSpeed(mgr);
  }
}

void CCreatureNavigateBehaviorGOC::OnAction_UseNavigationLogic(CStateManager& mgr, const CScriptMsg& msg,
                                                               const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    UseNavLogic(mgr, payload.mValue);
  }
}

CCreatureNavigateBehaviorGOC::CCreatureNavigateBehaviorGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mThinkSlot(this, &CCreatureNavigateBehaviorGOC::Think)
, mAnimationControllerId(kInvalidUniqueId)
, x8c_(kInvalidUniqueId)
, mSteeringId(kInvalidUniqueId)
, mPathFindId(kInvalidUniqueId)
, mPhysicsId(kInvalidUniqueId)
, mTurnBehaviorId(kInvalidUniqueId)
, mLogic(0)
, mDestinationEntityId(kInvalidUniqueId)
, mDirectionalLocoTurnToFaceTargetThreshold(CRelAngle::FromDegrees(Properties< SLdrCreatureNavigateBehavior >().x30_))
, mMoveDirection(0.f, 0.f, 0.f)
, mMoveFacing(0.f, 0.f, 1.f)
, mMoveSpeed(0.f)
, mLastMoveSpeed(0.f)
, mDesiredDistance(0.f)
, mDirectionalAnimationTime(0.f)
, mTurnDirection(0.f, 0.f, 0.f)
, mLastActiveFrame(-1)
, mTimeSinceDirectionalLocomotion(__FLT_MAX__)
, mSkidTurnDistance(-1.f)
, mSlowDownTime(-1.f)
, mSlowDownDistance(-1.f)
, mLastPathFindFrame(-1)
, mPathSearchResult(-1)
, mPointSearchResult(-1)
, x2ec_(-1)
, mHasGroundAnimations(false)
, mHasAirAnimations(false)
, mSupportsDirectionalLocomotion(false)
, mActive(false)
, x2f4_(false)
, x2f5_(false)
, mSlowingToStop(false)
, x2f7_(false)
, mSearched(false)
, mDeactivateSoon(false)
, mShouldAdjustPath(true)
, mExternalPathOver(false)
, mCustomSteeringUpdate()
, mOverrideLocomotion() {
  const TSLdrVector< rstl::rc_ptr< SLdrICreatureNavigationLogic > >& logics =
      Properties< SLdrCreatureNavigateBehavior >().x8_;
  mLogics.reserve(logics.size());
  for (const rstl::rc_ptr< SLdrICreatureNavigationLogic > logic : logics) {
    rstl::auto_ptr< ICreatureNavigationLogic > made = ICreatureNavigationLogic::BuildFromScriptData(logic);
    const rstl::rc_ptr< ICreatureNavigationLogic > shared(made.owns() ? made.release() : nullptr);
    if (shared) {
      mLogics.push_back(shared);
    }
  }
}

void CCreatureNavigateBehaviorGOC::Think(CStateManager& mgr, float dt) {
  if (mDeactivateSoon) {
    SetActive(mgr, false);
    Logic().Deactivate(mgr);
    mDeactivateSoon = false;
  }
  if (!mActive) {
    if (mPathRequest.valid() && mPathRequest->IsExpired(mgr)) {
      ReleaseRequest(mgr, mPathRequest);
    }
  } else {
    mLastActiveFrame = mgr.GetFrameCount();
    const CPathFindGOC& pathFind = *GetPathfindingComponent(mgr);
    if (Logic().ShouldUsePathFind()) {
      if (!mNavigation.IsAtJump() && !mNavigation.IsChangingAreas(mgr, pathFind) && !mSlowingToStop) {
        EAITaskScheduling scheduling = kAITS_Later;
        bool search = true;
        if (!IsPathOver(mgr) && IsPathBlocked(mgr, *pathFind.GetSearch())) {
          scheduling = kAITS_Soon;
        } else if (mSearched &&
                   (IsPathOver(mgr) ||
                    !((*mTargetPosition - EntityGOC()->Placement().mTranslation).MagSquared() > skSamePlaceSquared))) {
          search = false;
        }
        if (search) {
          TryPathSearchInternal(mgr, scheduling, kAITT_PathFindArea, mPathRequest);
        }
      }
    } else if (Logic().ShouldUsePointSearch() && !Logic().ShouldWait(mgr)) {
      const CPathFindPointSearch& points = *GetPathfindingComponent(mgr)->GetPointSearch();
      if (AreaOf(points).GetNumPoints() == 0) {
        RunPointPathSearch(mgr);
      }
    }
  }
  if ((!x2f4_ || mNavigation.GetLocomotionMode() != CPathFindNavigation::kLM_Directional) &&
      mTimeSinceDirectionalLocomotion < 0.1f) {
    mDirectionalAnimationTime += GetAnimationControllerProxy(mgr)->GetController().GetPreviousPlaybackRate() * dt;
  }
  mTimeSinceDirectionalLocomotion += dt;
  Logic().Think(mgr, dt);
}

CCreatureNavigateBehaviorGOC::~CCreatureNavigateBehaviorGOC() {}

void CCreatureNavigateBehaviorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (mLogics.size() != 0 && SetupRequiredComponents()) {
    SetupOptionalComponents();
    if (LoadLogics(mgr)) {
      ConnectEntityFunctors(mgr);
      mNavigation.ConnectNotifyNavigationJump({this, &CCreatureNavigateBehaviorGOC::IssueJumpRequest});
      mNavigation.ConnectNotifyNavigationClearObstruction(
          {this, &CCreatureNavigateBehaviorGOC::IssueClearObstructionRequest});
      EntityLoaded_SharedWithGenerationReset(mgr);
      return;
    }
  }
  mgr.ObjectManager().DeleteEntityRequest(*this);
}

bool CCreatureNavigateBehaviorGOC::SetupRequiredComponents() {
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
  x8c_ = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureMovement));
  mSteeringId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_Steering));
  mPathFindId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_PathFind));
  mPhysicsId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_DynamicActorCollision));
  return mAnimationControllerId != kInvalidUniqueId && x8c_ != kInvalidUniqueId && mSteeringId != kInvalidUniqueId &&
         mPathFindId != kInvalidUniqueId && mPhysicsId != kInvalidUniqueId;
}

void CCreatureNavigateBehaviorGOC::SetupOptionalComponents() {
  mTurnBehaviorId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureTurnBehavior));
}

void CCreatureNavigateBehaviorGOC::ConnectEntityFunctors(CStateManager& mgr) {
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, *EntityGOC(), kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureNavigateBehaviorGOC::ConnectFSM},
                                  CFSMControllerGOC::EConnectFSMPriority(1));
  }
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureNavigateBehaviorGOC::Reset});
  }
  CSteeringGOC* const steering = GetSteeringComponent(mgr);
  steering->ConnectProcessSteeringHandler({this, &CCreatureNavigateBehaviorGOC::ProcessSteeringHandler});
  steering->ConnectCollisionAvoidancePreferredVelocity({this, &CCreatureNavigateBehaviorGOC::GetPreferredVelocity},
                                                       NCreature::EPreferredVelocityPriority(0));
  steering->ConnectSteeringFinished({this, &CCreatureNavigateBehaviorGOC::OnSteeringFinished});
  GetMovementComponent(mgr)->ConnectMovementContextChanged(
      {this, &CCreatureNavigateBehaviorGOC::MovementContextChanged});
  if (CCreatureTurnBehaviorGOC* const turn = GetTurnBehavior(mgr)) {
    turn->ConnectStartedTurn({this, &CCreatureNavigateBehaviorGOC::StartedTurn});
    turn->ConnectAllowTurnFunctor({this, &CCreatureNavigateBehaviorGOC::AllowTurn});
  }
  mPathFindDeletingConnection = GetPathfindingComponent(mgr)->ConnectDeletingCallback(
      {this, &CCreatureNavigateBehaviorGOC::HandlePathFindComponentDeleting});
  if (CCreatureCollisionAvoidanceGOC* const avoidance =
          FindComponent< CCreatureCollisionAvoidanceGOC >(mgr, *EntityGOC(), kGOC_CreatureCollisionAvoidance)) {
    avoidance->ConnectAllowCollisionAvoidance({this, &CCreatureNavigateBehaviorGOC::AllowCollisionAvoidance});
  }
}

void CCreatureNavigateBehaviorGOC::IssueJumpRequest(CStateManager& mgr, const CVector3f& target) {
  Logic().IssueJumpRequest(mgr, target);
}

void CCreatureNavigateBehaviorGOC::IssueClearObstructionRequest(CStateManager& mgr, const CPathPoint& point) {
  Logic().IssueClearObstructionRequest(mgr, point);
}

void CCreatureNavigateBehaviorGOC::EntityLoaded_SharedWithGenerationReset(CStateManager& mgr) {
  CPathFindGOC& pathFind = *GetPathfindingComponent(mgr);
  const SLdrPathFindNavigationParameters& parameters = pathFind.GetNavigationParameters();
  mNavigation.SetTurnThresholds(CRelAngle::FromDegrees(parameters.x10_), CRelAngle::FromDegrees(parameters.x14_),
                                CRelAngle::FromDegrees(parameters.x18_));
  mNavigation.SetTurnSpeed(
      CRelAngle::FromDegrees(GetAnimationControllerComponent(mgr)->GetAnimationController().GetTurnSpeed()));
  mNavigation.SetPathFound(true);
  pathFind.SetLongestLookAhead(Logic().GetCommonData().xc_);
  CAnimationControllerProxy& animation = *GetAnimationControllerProxy(mgr);
  mSupportsDirectionalLocomotion = animation.HasAnyPASAnimation(skAnimState_DirectionalLocomotion);
  if (const CPASDatabase* const database = animation.GetAnimationData().GetGraph()->GetParamDatabase()) {
    const CPASAnimState* const state = database->GetAnimState(skAnimState_Locomotion);
    for (uint i = 0; i < uint(state->GetNumAnims()); ++i) {
      switch (state->GetAnimParmDataByIndex(i, 3).GetEnumValue()) {
      case 1:
        mHasGroundAnimations = true;
        break;
      case 3:
      case 4:
        mHasAirAnimations = true;
        break;
      }
    }
  }
}

void CCreatureNavigateBehaviorGOC::AreaEntitiesLoaded_SharedWithGenerationReset(CStateManager& mgr) {
  for (const rstl::rc_ptr< ICreatureNavigationLogic >& logic : mLogics) {
    logic->AreaEntitiesLoaded(mgr);
  }
}

void CCreatureNavigateBehaviorGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  RestoreAdjustPathFunctor(mgr);
  AreaEntitiesLoaded_SharedWithGenerationReset(mgr);
}

void CCreatureNavigateBehaviorGOC::AdjustPath(void* const data) {
  if (data != nullptr && mShouldAdjustPath && !mNavigation.GetLandTarget().valid()) {
    Logic().AdjustPath(*static_cast< CStateManager* >(data));
  }
}

void CCreatureNavigateBehaviorGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("NavigateToTarget_IsWithinDesiredDistance"),
       {this, &CCreatureNavigateBehaviorGOC::IsWithinDesiredDistance}},
      {FSM_NAME("NavigateToTarget_HasPath"), {this, &CCreatureNavigateBehaviorGOC::HasPath}},
      {FSM_NAME("NavigateToTarget_HasNoSearch"), {this, &CCreatureNavigateBehaviorGOC::HasNoSearch}},
      {FSM_NAME("NavigateToTarget_FSMPathSearchSucceeded"),
       {this, &CCreatureNavigateBehaviorGOC::FSMPathSearchSucceeded}},
      {FSM_NAME("NavigateToTarget_FSMPathSearchFailed"), {this, &CCreatureNavigateBehaviorGOC::FSMPathSearchFailed}},
      {FSM_NAME("NavigateToTarget_IsPathOver"), {this, &CCreatureNavigateBehaviorGOC::IsPathOver}},
      {FSM_NAME("NavigateToTarget_ShouldJump"), {this, &CCreatureNavigateBehaviorGOC::ShouldJump}},
      {FSM_NAME("NavigateToTarget_ShouldUsePathFind"), {this, &CCreatureNavigateBehaviorGOC::ShouldUsePathFind}},
      {FSM_NAME("NavigateToTarget_ShouldUsePointSearch"), {this, &CCreatureNavigateBehaviorGOC::ShouldUsePointSearch}},
      {FSM_NAME("NavigateToTarget_ShouldWait"), {this, &CCreatureNavigateBehaviorGOC::ShouldWait}},
      {FSM_NAME("NavigateToTarget_ShouldClearObstruction"),
       {this, &CCreatureNavigateBehaviorGOC::ShouldClearObstruction}},
      {FSM_NAME("NavigateToTarget_ShouldChangeMovementContext"),
       {this, &CCreatureNavigateBehaviorGOC::ShouldChangeMovementContext}},
      {FSM_NAME("NavigateToTarget_MovingAtMaxSpeed"), {this, &CCreatureNavigateBehaviorGOC::MovingAtMaxSpeed}},
      {FSM_NAME("NavigateToTarget_IsUsingLocomotionMode"),
       {this, &CCreatureNavigateBehaviorGOC::IsUsingLocomotionMode}},
      {FSM_NAME("NavigateToTarget_ShouldLedgeAssist"), {this, &CCreatureNavigateBehaviorGOC::ShouldLedgeAssist}},
      {FSM_NAME("NavigateToTarget_IsActive"), {this, &CCreatureNavigateBehaviorGOC::IsBehaviorActive}},
      {FSM_NAME("NavigateToTarget_IsSteppingUp"), {this, &CCreatureNavigateBehaviorGOC::IsSteppingUp}},
      {FSM_NAME("NavigateToTarget_IsFloating"), {this, &CCreatureNavigateBehaviorGOC::IsFloating}},
      {FSM_NAME("NavigateToTarget_IsMoving"), {this, &CCreatureNavigateBehaviorGOC::IsMoving}},
      {FSM_NAME("NavigateToTarget_IsUsingNavLogic"), {this, &CCreatureNavigateBehaviorGOC::IsUsingNavLogic}},
      {FSM_NAME("NavigateToTarget_HasNavLogic"), {this, &CCreatureNavigateBehaviorGOC::HasNavLogic}},
      {FSM_NAME("NavigateToTarget_AllowActiveTurns"), {this, &CCreatureNavigateBehaviorGOC::AllowActiveTurns}},
      {FSM_NAME("NavigateToTarget_ShouldActiveTurn"), {this, &CCreatureNavigateBehaviorGOC::ShouldActiveTurn}},
      {FSM_NAME("NavigateToTarget_AllowSkidTurns"), {this, &CCreatureNavigateBehaviorGOC::AllowSkidTurns}},
      {FSM_NAME("NavigateToTarget_ShouldSkidTurn"), {this, &CCreatureNavigateBehaviorGOC::ShouldSkidTurn}},
      {FSM_NAME("NavigateToTarget_IsApproachingDestination"),
       {this, &CCreatureNavigateBehaviorGOC::IsApproachingDestination}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("NavigateToTarget_SetTargetingModuleTargetAsNavTarget"),
       {this, &CCreatureNavigateBehaviorGOC::SetTargetingModuleTargetAsNavTarget}},
      {FSM_NAME("NavigateToTarget_TryPathSearch"), {this, &CCreatureNavigateBehaviorGOC::TryPathSearch}},
      {FSM_NAME("NavigateToTarget_SetDesiredDistance"), {this, &CCreatureNavigateBehaviorGOC::SetDesiredDistance}},
      {FSM_NAME("NavigateToTarget_SetShouldAdjustPath"), {this, &CCreatureNavigateBehaviorGOC::SetShouldAdjustPath}},
      {FSM_NAME("NavigateToTarget_CheckForLedgeAssist"), {this, &CCreatureNavigateBehaviorGOC::CheckForLedgeAssist}},
      {FSM_NAME("NavigateToTarget_CheckForLedgeAssistAlongPath"),
       {this, &CCreatureNavigateBehaviorGOC::CheckForLedgeAssistAlongPath}},
      {FSM_NAME("NavigateToTarget_RestoreDefaultDesiredDistance"),
       {this, &CCreatureNavigateBehaviorGOC::RestoreDefaultDesiredDistance}},
      {FSM_NAME("NavigateToTarget_OverrideMaxSpeed"), {this, &CCreatureNavigateBehaviorGOC::OverrideMaxSpeed}},
      {FSM_NAME("NavigateToTarget_RestoreDefaultMaxSpeed"),
       {this, &CCreatureNavigateBehaviorGOC::RestoreDefaultMaxSpeed}},
      {FSM_NAME("NavigateToTarget_UseNavLogic"), {this, &CCreatureNavigateBehaviorGOC::UseNavLogic}},
      {FSM_NAME("NavigateToTarget_CalculateSkidTurn"), {this, &CCreatureNavigateBehaviorGOC::CalculateSkidTurn}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
  const SFSMStateConnection states[] = {
      {FSM_NAME("NavigateToTarget_ForwardLocomotion"), {this, &CCreatureNavigateBehaviorGOC::ForwardLocomotion}},
      {FSM_NAME("NavigateToTarget_DirectionalLocomotion"),
       {this, &CCreatureNavigateBehaviorGOC::DirectionalLocomotion}},
      {FSM_NAME("NavigateToTarget_JumpToNextPathPoint"), {this, &CCreatureNavigateBehaviorGOC::JumpToNextPathPoint}},
      {FSM_NAME("NavigateToTarget_ClearObstruction"), {this, &CCreatureNavigateBehaviorGOC::ClearObstruction}},
      {FSM_NAME("NavigateToTarget_LedgeAssist"), {this, &CCreatureNavigateBehaviorGOC::LedgeAssist}},
      {FSM_NAME("NavigateToTarget_LoopingForward"), {this, &CCreatureNavigateBehaviorGOC::LoopingForward}},
      {FSM_NAME("NavigateToTarget_LoopingDirectional"), {this, &CCreatureNavigateBehaviorGOC::LoopingDirectional}},
      {FSM_NAME("NavigateToTarget_SlowToStop"), {this, &CCreatureNavigateBehaviorGOC::SlowToStop}},
      {FSM_NAME("NavigateToTarget_ActiveTurn"), {this, &CCreatureNavigateBehaviorGOC::ActiveTurn}},
      {FSM_NAME("NavigateToTarget_SkidTurn"), {this, &CCreatureNavigateBehaviorGOC::SkidTurn}},
      {FSM_NAME("NavigateToTarget_Approach"), {this, &CCreatureNavigateBehaviorGOC::ForwardLocomotionApproach}},
      {FSM_NAME("NavigateToTarget_DirectionalLocomotionInto"),
       {this, &CCreatureNavigateBehaviorGOC::DirectionalLocomotionInto}},
      {FSM_NAME("NavigateToTarget_DirectionalLocomotionOutOf"),
       {this, &CCreatureNavigateBehaviorGOC::DirectionalLocomotionOutOf}},
  };
  machine.ConnectStates(states, sizeof(states) / sizeof(states[0]));
  const SFSMSubFlowConnection subFlows[] = {
      {FSM_NAME("NavigateToTarget"), {this, &CCreatureNavigateBehaviorGOC::NavigateToTarget}},
  };
  machine.ConnectSubFlows(subFlows, sizeof(subFlows) / sizeof(subFlows[0]));
  for (const rstl::rc_ptr< ICreatureNavigationLogic >& logic : mLogics) {
    logic->ConnectFSM(machine);
  }
}

void CCreatureNavigateBehaviorGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  mMoveDirection = CVector3f(0.f, 0.f, 0.f);
  mMoveSpeed = 0.f;
  mLastMoveSpeed = 0.f;
  mMoveFacing = CVector3f(0.f, 0.f, 1.f);
  RestoreDefaultMaxSpeed(mgr);
  mSlowDownTime = -1.f;
  mSlowDownDistance = -1.f;
  RestoreDefaultDirectionalLocoTurnToFaceTargetTreshold();
  mDesiredDistance = 0.f;
  mDirectionalAnimationTime = 0.f;
  mTurnDirection = CVector3f(0.f, 0.f, 0.f);
  mLastActiveFrame = -1;
  mTimeSinceDirectionalLocomotion = __FLT_MAX__;
  mPathSearchResult = -1;
  mPointSearchResult = -1;
  mTargetPosition.clear();
  if (CPathFindGOC* const pathFind = CPathFindGOC::CastToPtr(mgr.ObjectManager().ComponentById(mPathFindId))) {
    pathFind->GetSearch()->SetObstructionTarget(kInvalidUniqueId);
    mNavigation.ShutDown(*pathFind);
  }
  mDestinationEntityId = kInvalidUniqueId;
  x2f7_ = false;
  mSearched = false;
  mActive = false;
  x2f4_ = false;
  x2f5_ = false;
  mSlowingToStop = false;
  x2ec_ = -1;
  mDeactivateSoon = false;
  mShouldAdjustPath = true;
  mExternalPathOver = false;
  mFacePosition.clear();
  mLogic = 0;
  for (const rstl::rc_ptr< ICreatureNavigationLogic >& logic : mLogics) {
    logic->Reset(mgr);
  }
  ReleaseRequest(mgr, mPathRequest);
  ReleaseRequest(mgr, mScriptedPathRequest);
}

const NCommonFunctors::EUpdateResult CCreatureNavigateBehaviorGOC::ProcessSteeringHandler(CStateManager& mgr,
                                                                                          const float dt) {
  NCommonFunctors::EUpdateResult result = NCommonFunctors::EUpdateResult(0);
  if (mActive) {
    result = Logic().ProcessSteeringHandler(mgr, dt);
    if (x2f7_ && !IsPathOver(mgr)) {
      const SLdrCommonNavigationData& data = Logic().GetCommonData();
      if (data.x32_) {
        const float range = data.x20_;
        if (range * range < GetPathfindingComponent(mgr)->GetSearch()->GetDistanceSquaredToNextJumpStart(
                                EntityGOC()->Placement().mTranslation)) {
          const float speed = mMoveDirection.Magnitude();
          GetSteeringComponent(mgr)->AvoidActors(mgr, data.x1c_, data.x20_, speed * data.x24_,
                                                 CSteeringGOC::TSeparationFunctor());
        }
      }
    }
  }
  if (!mCustomSteeringUpdate) {
    return result;
  }
  rstl::optional_object< CVector3f > face;
  rstl::optional_object< CVector3f > move;
  if (mActive) {
    face = mNavigation.GetFaceDirection();
    move = mNavigation.GetMoveDirection();
  } else {
    mMoveDirection = CVector3f(0.f, 0.f, 0.f);
    mMoveSpeed = 0.f;
  }
  mCustomSteeringUpdate(mgr, mMoveDirection, mMoveSpeed, mTargetPosition, face, move, dt);
  return NCommonFunctors::EUpdateResult(1);
}

const rstl::optional_object< CVector3f >
CCreatureNavigateBehaviorGOC::GetPreferredVelocity(const CStateManager& mgr) const {
  return mActive ? rstl::optional_object< CVector3f >(Logic().GetPreferredVelocity(mgr))
                 : rstl::optional_object< CVector3f >();
}

void CCreatureNavigateBehaviorGOC::OnSteeringFinished(CStateManager& mgr, const CVector3f& direction, const float dt) {
  Logic().OnSteeringFinished(mgr, direction, dt);
}

void CCreatureNavigateBehaviorGOC::MovementContextChanged(CStateManager& mgr, CCreatureMovementGOC& movement,
                                                          const NActorMovement::EContext context) {
  const bool jumping = Logic().IsJumping();
  if (context != NActorMovement::EContext(1) && jumping) {
    movement.Stop(mgr);
  }
  mNavigation.SetLandTargetPosition(rstl::optional_object< CVector3f >());
}

void CCreatureNavigateBehaviorGOC::StartedTurn(CStateManager& mgr) {
  SetMovement(CVector3f(0.f, 0.f, 0.f), 0.f);
}

const bool CCreatureNavigateBehaviorGOC::AllowTurn(const CStateManager& mgr) const {
  return GetPathfindingComponent(mgr)->CanTurnOnTheSpot();
}

void CCreatureNavigateBehaviorGOC::HandlePathFindComponentDeleting(CStateManager& mgr) {
  mNavigation.ShutDown(*GetPathfindingComponent(mgr));
}

const bool CCreatureNavigateBehaviorGOC::AllowCollisionAvoidance(const CStateManager& mgr) const {
  return Logic().AllowCollisionAvoidance(mgr);
}

bool CCreatureNavigateBehaviorGOC::IsWithinDesiredDistance(CStateManager& mgr, const CFSMProperties& properties) const {
  return IsWithinDesiredDistance();
}

bool CCreatureNavigateBehaviorGOC::IsWithinDesiredDistance() const {
  return mTargetPosition.valid() && 0.f < mDesiredDistance &&
         (*mTargetPosition - EntityGOC()->Placement().mTranslation).MagSquared() <= mDesiredDistance * mDesiredDistance;
}

bool CCreatureNavigateBehaviorGOC::HasPath(CStateManager& mgr, const CFSMProperties& properties) const {
  return x2f7_;
}

bool CCreatureNavigateBehaviorGOC::HasNoSearch(CStateManager& mgr, const CFSMProperties& properties) const {
  return !Logic().ShouldUsePathFind() && !Logic().ShouldUsePointSearch();
}

bool CCreatureNavigateBehaviorGOC::FSMPathSearchSucceeded(CStateManager& mgr, const CFSMProperties& properties) const {
  return FSMPathSearchSucceeded();
}

bool CCreatureNavigateBehaviorGOC::FSMPathSearchSucceeded() const {
  return mPathSearchResult == 0 || mPointSearchResult == 0;
}

bool CCreatureNavigateBehaviorGOC::FSMPathSearchFailed(CStateManager& mgr, const CFSMProperties& properties) const {
  return FSMPathSearchFailed();
}

bool CCreatureNavigateBehaviorGOC::FSMPathSearchFailed() const {
  return mPointSearchResult == 1 || 0 < mPathSearchResult;
}

bool CCreatureNavigateBehaviorGOC::IsPathOver(CStateManager& mgr, const CFSMProperties& properties) const {
  return IsPathOver(mgr);
}

bool CCreatureNavigateBehaviorGOC::IsPathOver(const CStateManager& mgr) const {
  const ICreatureNavigationLogic& logic = Logic();
  const CPathFindGOC& pathFind = *GetPathfindingComponent(mgr);
  return (logic.ShouldUsePathFind() && pathFind.GetSearch()->IsOver()) ||
         (logic.ShouldUsePointSearch() && pathFind.GetPointSearch()->GetWayPoints().size() == 0) || mExternalPathOver;
}

bool CCreatureNavigateBehaviorGOC::ShouldJump(CStateManager& mgr, const CFSMProperties& properties) const {
  return Logic().ShouldJump(mgr);
}

bool CCreatureNavigateBehaviorGOC::ShouldJump(const CStateManager& mgr) const {
  return Logic().ShouldJump(mgr);
}

bool CCreatureNavigateBehaviorGOC::ShouldUsePathFind(CStateManager& mgr, const CFSMProperties& properties) const {
  return Logic().ShouldUsePathFind();
}

bool CCreatureNavigateBehaviorGOC::ShouldUsePathFind() const {
  return Logic().ShouldUsePathFind();
}

bool CCreatureNavigateBehaviorGOC::ShouldUsePointSearch(CStateManager& mgr, const CFSMProperties& properties) const {
  return Logic().ShouldUsePointSearch();
}

bool CCreatureNavigateBehaviorGOC::ShouldUsePointSearch() const {
  return Logic().ShouldUsePointSearch();
}

bool CCreatureNavigateBehaviorGOC::ShouldWait(CStateManager& mgr, const CFSMProperties& properties) const {
  return Logic().ShouldWait(mgr);
}

bool CCreatureNavigateBehaviorGOC::ShouldWait(const CStateManager& mgr) const {
  return Logic().ShouldWait(mgr);
}

bool CCreatureNavigateBehaviorGOC::ShouldClearObstruction(CStateManager& mgr, const CFSMProperties& properties) const {
  return Logic().ShouldClearObstruction(mgr);
}

bool CCreatureNavigateBehaviorGOC::ShouldClearObstruction(const CStateManager& mgr) const {
  return Logic().ShouldClearObstruction(mgr);
}

bool CCreatureNavigateBehaviorGOC::ShouldChangeMovementContext(CStateManager& mgr,
                                                               const CFSMProperties& properties) const {
  return Logic().ShouldChangeMovementContext(mgr);
}

bool CCreatureNavigateBehaviorGOC::ShouldChangeMovementContext(const CStateManager& mgr) const {
  return Logic().ShouldChangeMovementContext(mgr);
}

bool CCreatureNavigateBehaviorGOC::MovingAtMaxSpeed(CStateManager& mgr, const CFSMProperties& properties) const {
  return MovingAtMaxSpeed(mgr);
}

bool CCreatureNavigateBehaviorGOC::MovingAtMaxSpeed(const CStateManager& mgr) const {
  const float speed = mMoveSpeed;
  return Logic().GetMaxSpeed(mgr) <= speed;
}

bool CCreatureNavigateBehaviorGOC::IsUsingLocomotionMode(CStateManager& mgr, const CFSMProperties& properties) const {
  if (const SLdrFSMEditorTriggerWithPASEnum* const data = SLdrFSMEditorTriggerWithPASEnum::GetProperties(properties)) {
    return mNavigation.GetLocomotionMode() == data->mParameter.GetValue();
  }
  return false;
}

bool CCreatureNavigateBehaviorGOC::ShouldLedgeAssist(CStateManager& mgr, const CFSMProperties& properties) const {
  return Logic().ShouldLedgeAssist();
}

bool CCreatureNavigateBehaviorGOC::ShouldLedgeAssist() const {
  return Logic().ShouldLedgeAssist();
}

bool CCreatureNavigateBehaviorGOC::IsBehaviorActive(CStateManager& mgr, const CFSMProperties& properties) const {
  return mActive;
}

bool CCreatureNavigateBehaviorGOC::IsSteppingUp(CStateManager& mgr, const CFSMProperties& properties) const {
  return Logic().IsSteppingUp();
}

bool CCreatureNavigateBehaviorGOC::IsFloating(CStateManager& mgr, const CFSMProperties& properties) const {
  return x2f5_;
}

bool CCreatureNavigateBehaviorGOC::IsMoving(CStateManager& mgr, const CFSMProperties& properties) const {
  return (mActive || mDeactivateSoon) && 0.1f < mMoveSpeed;
}

bool CCreatureNavigateBehaviorGOC::IsUsingNavLogic(CStateManager& mgr, const CFSMProperties& properties) const {
  if (const SLdrFSMEditorTriggerWithDataEnumValue* const data =
          SLdrFSMEditorTriggerWithDataEnumValue::GetProperties(properties)) {
    return IsUsingNavLogic(data->xc_);
  }
  return false;
}

bool CCreatureNavigateBehaviorGOC::IsUsingNavLogic(const CDataEnumValue& name) const {
  return Logic().GetCommonData().x0_ == name;
}

bool CCreatureNavigateBehaviorGOC::HasNavLogic(CStateManager& mgr, const CFSMProperties& properties) const {
  if (const SLdrFSMEditorTriggerWithDataEnumValue* const data =
          SLdrFSMEditorTriggerWithDataEnumValue::GetProperties(properties)) {
    return HasNavLogic(data->xc_);
  }
  return false;
}

bool CCreatureNavigateBehaviorGOC::HasNavLogic(const CDataEnumValue& name) const {
  for (const rstl::rc_ptr< ICreatureNavigationLogic > logic : mLogics) {
    if (logic->GetCommonData().x0_ == name) {
      return true;
    }
  }
  return false;
}

bool CCreatureNavigateBehaviorGOC::AllowActiveTurns(CStateManager& mgr, const CFSMProperties& properties) const {
  return Logic().AllowActiveTurns();
}

// Whether there is room for an animation that turns it to its way before it goes.
bool CCreatureNavigateBehaviorGOC::ShouldActiveTurn(CStateManager& mgr, const CFSMProperties& properties) const {
  const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(EntityGOC()->GetArea()->GetId());
  if (!area) {
    return false;
  }
  const CPathFindGOC& pathFind = *GetPathfindingComponent(mgr);
  const CPathFindSearch::TPoints& points = pathFind.GetSearch()->GetWayPoints();
  if (points.size() <= 1) {
    return false;
  }
  const CVector3f position = EntityGOC()->Placement().mTranslation;
  const int next = NCreatureNavigate::PointsTooCloseForTurn(points[0].GetPointWR(), points[1].GetPointWR()) ? 2 : 1;
  if (next >= points.size()) {
    return false;
  }
  const CVector3f toNext = points[next].GetPointWR() - position;
  if (!toNext.IsNormalizable() || GetTurnBehavior(mgr) == nullptr) {
    return false;
  }
  const CTransform4f& xf = EntityGOC()->Placement().mTransform;
  const float angle = Degrees(CVector3f::GetAngleDiff(FacingOf(xf), toNext.AsNormalized()));
  if (angle < Logic().GetCommonData().x28_) {
    return false;
  }
  const int side = CVector3f::Dot(SideOf(xf), toNext) < 0.f ? 2 : 1;
  const CPASAnimParmData parameters =
      CPASAnimParmData(skAnimState_ActiveTurn, CPASAnimParm::FromEnum(side), CPASAnimParm::FromReal32(angle),
                       CPASAnimParm::FromEnum(GetAnimationControllerComponent(mgr)->GetAnimationController().GetLocomotionState().GetState()));
  const CChar& character = GetAnimationControllerProxy(mgr)->GetAnimationData();
  const int anim = character.FindBestPASAnimation(parameters, area->Random(), -1).second;
  if (anim == -1) {
    return false;
  }
  CCoordsNoScale buffer;
  const CCoordsNoScale* const movement = character.GetAverageMovement(anim, &buffer);
  if (movement == nullptr) {
    return false;
  }
  const float scale = CalculateTurnAnimScaling(mgr, anim, NCreaturePasDefs::EAnimationState(skAnimState_ActiveTurn));
  const CVector3f move = movement->GetTranslation() * scale;
  const float distanceSquared = move.MagSquared();
  const float longest = pathFind.GetSearch()->GetPathLength() * 2.f;
  if (longest * longest < distanceSquared || toNext.MagSquared() < distanceSquared) {
    return false;
  }
  const CVector3f ahead = xf * (CVector3f(0.f, 0.f, 1.f) * move.GetZ()) - PlaceOf(xf);
  const float length = ahead.Magnitude();
  if (0.f < length &&
      pathFind.GetSearch()->NavMeshRayCast(PlaceOf(xf), CUnitVector3f(ahead / length), length, length, 1u).mHit) {
    return false;
  }
  const CUnitVector3f direction(xf.Rotate(move));
  const float distance = FastSqrtF(distanceSquared);
  return !pathFind.GetSearch()->NavMeshRayCast(PlaceOf(xf), direction, distance, distance, 1u).mHit;
}

bool CCreatureNavigateBehaviorGOC::AllowSkidTurns(CStateManager& mgr, const CFSMProperties& properties) const {
  return Logic().AllowSkidTurns();
}

bool CCreatureNavigateBehaviorGOC::ShouldSkidTurn(CStateManager& mgr, const CFSMProperties& properties) const {
  if (mSkidTurnDistance < 0.f) {
    return false;
  }
  if (close_enough(mSkidTurnDistance, 0.f)) {
    return true;
  }
  const CPathFindSearch::TPoints& points = GetPathfindingComponent(mgr)->GetSearch()->GetWayPoints();
  const int next = NCreatureNavigate::PointsTooCloseForTurn(points[0].GetPointWR(), points[1].GetPointWR()) ? 2 : 1;
  if (next >= points.size()) {
    return false;
  }
  const CVector3f position = EntityGOC()->Placement().mTranslation;
  return close_enough((position - points[next].GetPointWR()).Magnitude(), mSkidTurnDistance, 0.25f);
}

// Close enough for the animation that ends at the target.
bool CCreatureNavigateBehaviorGOC::IsApproachingDestination(CStateManager& mgr,
                                                            const CFSMProperties& properties) const {
  const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(EntityGOC()->GetArea()->GetId());
  if (!area) {
    return false;
  }
  const CPathFindSearch::TPoints& points = GetPathfindingComponent(mgr)->GetSearch()->GetWayPoints();
  if (points.size() >= 3) {
    return false;
  }
  CPASAnimParmData parameters(-1, CPASAnimParmData::Parms());
  if (mNavigation.GetLocomotionMode() == CPathFindNavigation::kLM_Directional) {
    const CAnimationController& controller = GetAnimationControllerComponent(mgr)->GetAnimationController();
    CPASAnimParmData::Parms wanted(8, CPASAnimParm::NoParameter());
    wanted[0] = CPASAnimParm::FromEnum(5);
    wanted[1] = CPASAnimParm::FromEnum(0);
    const rstl::optional_object< CFSMParameterData > remapped =
        controller.ParameterRemap(mgr, CFSMParameterData(skAnimState_DirectionalApproach, wanted));
    parameters = CPASAnimParmData(skAnimState_DirectionalApproach, remapped.valid() ? remapped->GetParms() : wanted);
  } else if (mNavigation.GetLocomotionMode() == CPathFindNavigation::kLM_Forward) {
    const CAnimationController& controller = GetAnimationControllerComponent(mgr)->GetAnimationController();
    CPASAnimParmData::Parms wanted(8, CPASAnimParm::NoParameter());
    wanted[0] = CPASAnimParm::FromEnum(5);
    wanted[1] = CPASAnimParm::FromEnum(0);
    wanted[2] = CPASAnimParm::FromEnum(0);
    wanted[3] = CPASAnimParm::FromReal32(0.f);
    const rstl::optional_object< CFSMParameterData > remapped =
        controller.ParameterRemap(mgr, CFSMParameterData(skAnimState_Approach, wanted));
    parameters = CPASAnimParmData(skAnimState_Approach, remapped.valid() ? remapped->GetParms() : wanted);
  }
  const CChar& character = GetAnimationControllerProxy(mgr)->GetAnimationData();
  const int anim = character.FindBestPASAnimation(parameters, area->Random(), -1).second;
  if (anim == -1) {
    return false;
  }
  CCoordsNoScale buffer;
  const CCoordsNoScale* const movement = character.GetAverageMovement(anim, &buffer);
  if (movement == nullptr) {
    return false;
  }
  const float length = CMath::FastMax(mDesiredDistance, movement->GetTranslation().GetZ());
  const float distance = (points[points.size() - 1].GetPointWR() - EntityGOC()->Placement().mTranslation).Magnitude();
  return length * 0.5f < distance && distance < length;
}

void CCreatureNavigateBehaviorGOC::SetTargetingModuleTargetAsNavTarget(CStateManager& mgr,
                                                                       const CFSMProperties& properties,
                                                                       const float dt) {
  if (const CCreatureTargetingGOC* const targeting =
          FindComponent< CCreatureTargetingGOC >(mgr, *EntityGOC(), kGOC_CreatureTargeting)) {
    if (const CEntityGOC* const target = targeting->GetBaseTargetForNavigationEntityGOC(mgr)) {
      SetTargetPosition(target->Placement().mTranslation);
      SetPinDestinationToTargetEntityId(mgr, target->GetUniqueId());
    }
  }
}

void CCreatureNavigateBehaviorGOC::TryPathSearch(CStateManager& mgr, const CFSMProperties& properties, const float dt) {
  TryPathSearchFromFSM(mgr);
}

void CCreatureNavigateBehaviorGOC::SetDesiredDistance(CStateManager& mgr, const CFSMProperties& properties,
                                                      const float dt) {
  if (const SLdrFSMEditorFunctionWithReal32Data* const data =
          SLdrFSMEditorFunctionWithReal32Data::GetProperties(properties)) {
    mDesiredDistance = data->xc_;
  }
}

void CCreatureNavigateBehaviorGOC::SetShouldAdjustPath(CStateManager& mgr, const CFSMProperties& properties,
                                                       const float dt) {
  if (const SLdrFSMEditorFunctionWithIntegerData* const data =
          SLdrFSMEditorFunctionWithIntegerData::GetProperties(properties)) {
    mShouldAdjustPath = data->xc_ != 0;
  }
}

void CCreatureNavigateBehaviorGOC::CheckForLedgeAssist(CStateManager& mgr, const CFSMProperties& properties,
                                                       const float dt) {
  Logic().CheckForLedgeAssist(mgr, dt);
}

void CCreatureNavigateBehaviorGOC::CheckForLedgeAssist(const CStateManager& mgr, const float dt) {
  Logic().CheckForLedgeAssist(mgr, dt);
}

void CCreatureNavigateBehaviorGOC::CheckForLedgeAssistAlongPath(CStateManager& mgr, const CFSMProperties& properties,
                                                                const float dt) {
  if (!Logic().ShouldUsePathFind()) {
    return;
  }
  Logic().ResetLedgeAssist();
  const CPathFindSearch& search = *GetPathfindingComponent(mgr)->GetSearch();
  if ((search.GetFlags() & 0x10) != 0) {
    if (const CPhysicsObject* const physics = GetPhysicsComponent(mgr)->GetPhysicsObject(mgr)) {
      if (search.GetDistanceSquaredToNextStepUp(physics->GetState().GetTranslation()) < 25.f) {
        Logic().CheckForLedgeAssist(mgr, dt);
      }
    }
  }
}

void CCreatureNavigateBehaviorGOC::RestoreDefaultDesiredDistance(CStateManager& mgr, const CFSMProperties& properties,
                                                                 const float dt) {
  mDesiredDistance = 0.f;
}

void CCreatureNavigateBehaviorGOC::OverrideMaxSpeed(CStateManager& mgr, const CFSMProperties& properties,
                                                    const float dt) {
  if (const SLdrFSMEditorFunctionWithPASEnum* const data =
          SLdrFSMEditorFunctionWithPASEnum::GetProperties(properties)) {
    OverrideMaxSpeed(mgr, NCreaturePasDefs::ELocomotionAnimation(data->mParameter.GetValue()));
  }
}

void CCreatureNavigateBehaviorGOC::OverrideMaxSpeed(CStateManager& mgr, const float speed) {
  mMaxSpeedOverride = speed;
  UpdateSteeringMaxSpeed(mgr);
}

void CCreatureNavigateBehaviorGOC::OverrideMaxSpeed(CStateManager& mgr,
                                                    const NCreaturePasDefs::ELocomotionAnimation speed) {
  if (int(speed) >= 1 && int(speed) <= 4) {
    mMaxSpeedAnimationOverride = speed;
    UpdateSteeringMaxSpeed(mgr);
  }
}

void CCreatureNavigateBehaviorGOC::RestoreDefaultMaxSpeed(CStateManager& mgr, const CFSMProperties& properties,
                                                          const float dt) {
  RestoreDefaultMaxSpeed(mgr);
}

void CCreatureNavigateBehaviorGOC::RestoreDefaultMaxSpeed(CStateManager& mgr) {
  mMaxSpeedOverride.clear();
  mMaxSpeedAnimationOverride.clear();
  UpdateSteeringMaxSpeed(mgr);
}

void CCreatureNavigateBehaviorGOC::UseNavLogic(CStateManager& mgr, const CFSMProperties& properties, const float dt) {
  if (const SLdrFSMEditorFunctionWithDataEnumValue* const data =
          SLdrFSMEditorFunctionWithDataEnumValue::GetProperties(properties)) {
    UseNavLogic(mgr, data->xc_);
  }
}

void CCreatureNavigateBehaviorGOC::UseNavLogic(CStateManager& mgr, const CDataEnumValue& name) {
  for (int i = 0; i < mLogics.size(); ++i) {
    if (mLogics[i]->GetCommonData().x0_ == name) {
      if (mLogic == i) {
        return;
      }
      Logic().Deactivate(mgr);
      mLogic = i;
      mLogics[i]->Activate(mgr);
      return;
    }
  }
}

void CCreatureNavigateBehaviorGOC::CalculateSkidTurn(CStateManager& mgr, const CFSMProperties& properties,
                                                     const float dt) {
  CalculateSkidTurn(mgr);
}

// Looks for a turn that the creature can slide through, and how far from it that has to begin.
void CCreatureNavigateBehaviorGOC::CalculateSkidTurn(CStateManager& mgr) {
  mSkidTurnDistance = -1.f;
  if (ShouldSkidReverse(mgr)) {
    mSkidTurnDistance = 0.f;
    return;
  }
  const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(EntityGOC()->GetArea()->GetId());
  if (!area) {
    return;
  }
  const CPathFindGOC& pathFind = *GetPathfindingComponent(mgr);
  const CPathFindSearch::TPoints& points = pathFind.GetSearch()->GetWayPoints();
  if (points.size() <= 2) {
    return;
  }
  const CVector3f position = EntityGOC()->Placement().mTranslation;
  const bool tooClose = NCreatureNavigate::PointsTooCloseForTurn(points[0].GetPointWR(), points[1].GetPointWR());
  const int after = tooClose ? 3 : 2;
  if (after >= points.size()) {
    return;
  }
  const CVector3f corner = points[tooClose ? 2 : 1].GetPointWR();
  const CVector3f end = points[after].GetPointWR();
  const CVector3f toCorner = corner - position;
  const CVector3f toEnd = end - corner;
  if (!toCorner.IsNormalizable() || !toEnd.IsNormalizable()) {
    return;
  }
  if (CVector3f::Dot(FacingOf(EntityGOC()->Placement().mTransform), toCorner.AsNormalized()) < skMinStraightCosine) {
    return;
  }
  const float angle = Degrees(CVector3f::GetAngleDiff(toEnd, toCorner));
  const SLdrCommonNavigationData& data = Logic().GetCommonData();
  if (!(data.x28_ <= angle) && !close_enough(angle, data.x28_, 1.f)) {
    return;
  }
  const int side =
      toCorner.GetZ() * toEnd.GetX() + toCorner.GetY() * toEnd.GetY() - toCorner.GetX() * toEnd.GetZ() < 0.f ? 2 : 1;
  const CPASAnimParmData parameters =
      TurnParameters(side, angle,
                     GetAnimationControllerComponent(mgr)->GetAnimationController().GetLocomotionState().GetState());
  const CChar& character = GetAnimationControllerProxy(mgr)->GetAnimationData();
  const int anim = character.FindBestPASAnimation(parameters, area->Random(), -1).second;
  if (anim == -1) {
    return;
  }
  CCoordsNoScale buffer;
  const CCoordsNoScale* const movement = character.GetAverageMovement(anim, &buffer);
  if (movement == nullptr) {
    return;
  }
  const float scale = CalculateTurnAnimScaling(mgr, anim, NCreaturePasDefs::EAnimationState(skAnimState_SkidTurn));
  const CVector3f move = movement->GetTranslation() * scale;
  const CTransform4f& xf = EntityGOC()->Placement().mTransform;
  const float radians = angle * 0.0027777778f * 6.2831855f;
  const float sine = CMath::FastSinR(radians);
  const float cosine = CMath::FastCosR(radians);
  const float tangent = close_enough(cosine, 0.f) ? 1.f : sine / cosine;
  if (toEnd.MagSquared() < move.MagSquared()) {
    return;
  }
  CVector3f place = xf * (CVector3f(0.f, 0.f, 1.f) * move.GetZ());
  if (pathFind.GetSearch()->FindClosestReachableRegionCentroid(place, place, 0.1f) != kPSR_Success) {
    return;
  }
  CVector3f direction = xf.Rotate(move);
  const float length = direction.NormalizeOrZeroWithMagnitude();
  if (!pathFind.GetSearch()
           ->NavMeshRayCast(PlaceOf(xf), CUnitVector3f(direction.GetX(), direction.GetY(), direction.GetZ()), length,
                            length, 1u)
           .mHit) {
    mSkidTurnDistance = __builtin_fabsf(move.GetZ()) - __builtin_fabsf(move.GetX()) / tangent;
  }
}

void CCreatureNavigateBehaviorGOC::ForwardLocomotion(CStateManager& mgr, const EFSMStateMsg msg,
                                                     const CFSMProperties& properties, const float dt) {
  switch (int(msg)) {
  case 0:
    x2f4_ = true;
    SetMovementConstraintFlagsIfNeeded(mgr, CAnimationMovementHandler::skMovementFlagsStopTranslation.GetBits());
    break;
  case 2:
    x2f4_ = false;
    SetMovementConstraintFlagsIfNeeded(mgr, CAnimationMovementHandler::skMovementFlagsNone.GetBits());
    break;
  }
  Logic().ForwardLocomotion(mgr, msg, properties, dt);
}

void CCreatureNavigateBehaviorGOC::DirectionalLocomotion(CStateManager& mgr, const EFSMStateMsg msg,
                                                         const CFSMProperties& properties, const float dt) {
  DirectionalLocomotion_Internal(mgr, msg, properties, dt);
  Logic().DirectionalLocomotion(mgr, msg, properties, dt);
}

void CCreatureNavigateBehaviorGOC::JumpToNextPathPoint(CStateManager& mgr, const EFSMStateMsg msg,
                                                       const CFSMProperties& properties, const float dt) {
  Logic().JumpToNextPathPoint(mgr, msg, properties, dt);
}

void CCreatureNavigateBehaviorGOC::ClearObstruction(CStateManager& mgr, const EFSMStateMsg msg,
                                                    const CFSMProperties& properties, const float dt) {
  Logic().ClearObstruction(mgr, msg, properties, dt);
}

void CCreatureNavigateBehaviorGOC::LedgeAssist(CStateManager& mgr, const EFSMStateMsg msg,
                                               const CFSMProperties& properties, const float dt) {
  Logic().LedgeAssist(mgr, msg, properties, dt);
}

void CCreatureNavigateBehaviorGOC::LoopingForward(CStateManager& mgr, const EFSMStateMsg msg,
                                                  const CFSMProperties& properties, const float dt) {
  ForwardLocomotion_External(msg);
  Logic().LoopingForward(mgr, msg, properties, dt);
}

void CCreatureNavigateBehaviorGOC::LoopingDirectional(CStateManager& mgr, const EFSMStateMsg msg,
                                                      const CFSMProperties& properties, const float dt) {
  DirectionalLocomotion_Internal(mgr, msg, properties, dt);
  Logic().LoopingDirectional(mgr, msg, properties, dt);
}

void CCreatureNavigateBehaviorGOC::SlowToStop(CStateManager& mgr, const EFSMStateMsg msg,
                                              const CFSMProperties& properties, const float dt) {
  switch (int(msg)) {
  case 0:
    mSlowingToStop = true;
    mDeactivateSoon = false;
    break;
  case 2:
    mSlowingToStop = false;
    mDeactivateSoon = true;
    break;
  }
  Logic().SlowToStop(mgr, msg, properties, dt);
}

void CCreatureNavigateBehaviorGOC::ActiveTurn(CStateManager& mgr, const EFSMStateMsg msg,
                                              const CFSMProperties& properties, const float dt) {
  switch (int(msg)) {
  case 0: {
    CAnimationController& controller = GetAnimationControllerProxy(mgr)->GetController();
    SetMovementConstraintFlagsIfNeeded(mgr, CAnimationMovementHandler::skMovementFlagsStopTranslation.GetBits());
    controller.LocomotionState().SetSpeed(0.f);
    const float scale = CalculateTurnAnimScaling(mgr, OneShotAnimationOf(mgr, controller, properties),
                                                 NCreaturePasDefs::EAnimationState(skAnimState_ActiveTurn));
    CAnimationMovementHandler& handler = GetAnimationControllerComponent(mgr)->MovementHandler();
    handler.SetRotationScale(scale);
    handler.SetScale(CVector3f(1.f, 1.f, 1.f) * scale);
    break;
  }
  case 1:
    mLastMoveSpeed = mMoveSpeed;
    mMoveSpeed = NProjectile::GetTargetVelocity(mgr, *EntityGOC()).Magnitude();
    break;
  case 2: {
    SetMovementConstraintFlagsIfNeeded(mgr, CAnimationMovementHandler::skMovementFlagsNone.GetBits());
    CAnimationMovementHandler& handler = GetAnimationControllerComponent(mgr)->MovementHandler();
    handler.SetScale(CVector3f(1.f, 1.f, 1.f));
    handler.SetRotationScale(1.f);
    break;
  }
  }
  Logic().ActiveTurn(mgr, msg, properties, dt);
  GetAnimationControllerProxy(mgr)->OneShotAnimation(mgr, msg, properties, dt);
}

void CCreatureNavigateBehaviorGOC::SkidTurn(CStateManager& mgr, const EFSMStateMsg msg,
                                            const CFSMProperties& properties, const float dt) {
  switch (int(msg)) {
  case 0: {
    CAnimationController& controller = GetAnimationControllerProxy(mgr)->GetController();
    SetMovementConstraintFlagsIfNeeded(mgr, CAnimationMovementHandler::skMovementFlagsStopTranslation.GetBits());
    controller.LocomotionState().SetSpeed(__builtin_fabsf(mMoveSpeed));
    const int anim = OneShotAnimationOf(mgr, controller, properties);
    const float scale = CalculateTurnAnimScaling(mgr, anim, NCreaturePasDefs::EAnimationState(skAnimState_SkidTurn));
    CAnimationMovementHandler& handler = GetAnimationControllerComponent(mgr)->MovementHandler();
    handler.SetRotationScale(scale);
    handler.SetScale(CVector3f(1.f, 1.f, 1.f) * scale);
    handler.SetPlaybackScale(CalculateAnimSpeedScaling(mgr, anim));
    break;
  }
  case 1: {
    mLastMoveSpeed = mMoveSpeed;
    mMoveSpeed = NProjectile::GetTargetVelocity(mgr, *EntityGOC()).Magnitude();
    CAnimationMovementHandler& handler = GetAnimationControllerComponent(mgr)->MovementHandler();
    const float playback = handler.GetPlaybackScale();
    if (!close_enough(playback, 1.f)) {
      handler.SetPlaybackScale(playback + dt * 5.f * (1.f - playback));
    }
    break;
  }
  case 2: {
    SetMovementConstraintFlagsIfNeeded(mgr, CAnimationMovementHandler::skMovementFlagsNone.GetBits());
    CAnimationMovementHandler& handler = GetAnimationControllerComponent(mgr)->MovementHandler();
    handler.SetScale(CVector3f(1.f, 1.f, 1.f));
    handler.SetRotationScale(1.f);
    handler.SetPlaybackScale(1.f);
    mSkidTurnDistance = -1.f;
    break;
  }
  }
  Logic().SkidTurn(mgr, msg, properties, dt);
  GetAnimationControllerProxy(mgr)->OneShotAnimation(mgr, msg, properties, dt);
}

void CCreatureNavigateBehaviorGOC::ForwardLocomotionApproach(CStateManager& mgr, const EFSMStateMsg msg,
                                                             const CFSMProperties& properties, const float dt) {
  switch (int(msg)) {
  case 0: {
    CAnimationController& controller = GetAnimationControllerProxy(mgr)->GetController();
    SetMovementConstraintFlagsIfNeeded(mgr, CAnimationMovementHandler::skMovementFlagsStopTranslation.GetBits());
    controller.LocomotionState().SetSpeed(__builtin_fabsf(mMoveSpeed));
    float scale = 1.f;
    float rotationScale = 1.f;
    CalculateApproachAnimScaling(mgr, OneShotAnimationOf(mgr, controller, properties), scale, rotationScale);
    CAnimationMovementHandler& handler = GetAnimationControllerComponent(mgr)->MovementHandler();
    handler.SetScale(CVector3f(1.f, 1.f, 1.f) * scale);
    handler.SetRotationScale(rotationScale);
    break;
  }
  case 1:
    mLastMoveSpeed = mMoveSpeed;
    mMoveSpeed = NProjectile::GetTargetVelocity(mgr, *EntityGOC()).Magnitude();
    break;
  case 2: {
    SetMovementConstraintFlagsIfNeeded(mgr, CAnimationMovementHandler::skMovementFlagsNone.GetBits());
    CAnimationMovementHandler& handler = GetAnimationControllerComponent(mgr)->MovementHandler();
    handler.SetScale(CVector3f(1.f, 1.f, 1.f));
    handler.SetRotationScale(1.f);
    mLastMoveSpeed = mMoveSpeed;
    mMoveSpeed = 0.f;
    break;
  }
  }
  Logic().ForwardLocomotionApproach(mgr, msg, properties, dt);
  GetAnimationControllerProxy(mgr)->OneShotAnimation(mgr, msg, properties, dt);
}

void CCreatureNavigateBehaviorGOC::DirectionalLocomotionInto(CStateManager& mgr, const EFSMStateMsg msg,
                                                             const CFSMProperties& properties, const float dt) {
  DirectionalLocomotion_Internal(mgr, msg, properties, dt);
  GetAnimationControllerProxy(mgr)->OneShotAnimation(mgr, msg, properties, dt);
}

void CCreatureNavigateBehaviorGOC::DirectionalLocomotionOutOf(CStateManager& mgr, const EFSMStateMsg msg,
                                                              const CFSMProperties& properties, const float dt) {
  DirectionalLocomotion_Internal(mgr, msg, properties, dt);
  GetAnimationControllerProxy(mgr)->OneShotAnimation(mgr, msg, properties, dt);
}

void CCreatureNavigateBehaviorGOC::NavigateToTarget(CStateManager& mgr, const EFSMStateMsg msg,
                                                    const CFSMProperties& properties, const float dt) {
  switch (int(msg)) {
  case 0:
    SetActive(mgr, true);
    if (CCreatureTurnBehaviorGOC* const turn = GetTurnBehavior(mgr)) {
      turn->PushGetDesiredFaceDirOverrideFunctor({this, &CCreatureNavigateBehaviorGOC::GetDesiredFaceDir});
      turn->PushGetTurnThresholdOverrideFunctor({this, &CCreatureNavigateBehaviorGOC::GetTurnThreshold});
    }
    Logic().Activate(mgr);
    Logic().ConnectFunctors(mgr);
    mDeactivateSoon = false;
    mLastActiveFrame = mgr.GetFrameCount();
    UpdateLocomotionStateOverrideFunctor(mgr, msg);
    break;
  case 1:
    UpdatePathFind(mgr, msg, dt);
    mDeactivateSoon = false;
    break;
  case 2:
    if (!x2f5_) {
      mDeactivateSoon = true;
      GetAnimationControllerComponent(mgr)->MovementHandler().SetFlags(CAnimationMovementHandler::skMovementFlagsNone);
    }
    Logic().DisconnectFunctors(mgr);
    if (CCreatureTurnBehaviorGOC* const turn = GetTurnBehavior(mgr)) {
      turn->PopGetDesiredFaceDirOverrideFunctor({this, &CCreatureNavigateBehaviorGOC::GetDesiredFaceDir});
      turn->PopGetTurnThresholdOverrideFunctor({this, &CCreatureNavigateBehaviorGOC::GetTurnThreshold});
    }
    UpdateLocomotionStateOverrideFunctor(mgr, msg);
    break;
  }
}

NGeneration::EResetResult
CCreatureNavigateBehaviorGOC::ResetForGeneration(CStateManager& mgr, const NGeneration::SGenerateOptions& options) {
  if (SetupRequiredComponents()) {
    SetupOptionalComponents();
    if (LoadLogics(mgr)) {
      EntityLoaded_SharedWithGenerationReset(mgr);
      AreaEntitiesLoaded_SharedWithGenerationReset(mgr);
      Reset(mgr, NResetObject::SResetContext(0));
      return NGeneration::EResetResult(0);
    }
  }
  mgr.ObjectManager().DeleteEntityRequest(*this);
  return NGeneration::EResetResult(0);
}

void CCreatureNavigateBehaviorGOC::CancelPathFindRequest(CStateManager& mgr) {
  ReleaseRequest(mgr, mPathRequest);
}

void CCreatureNavigateBehaviorGOC::RestoreDefaultDirectionalLocoTurnToFaceTargetTreshold() {
  mDirectionalLocoTurnToFaceTargetThreshold = CRelAngle::FromDegrees(Properties< SLdrCreatureNavigateBehavior >().x30_);
}

void CCreatureNavigateBehaviorGOC::SetActive(CStateManager& mgr, const bool active) {
  if (mActive == active) {
    return;
  }
  mActive = active;
  CPathFindGOC& pathFind = *GetPathfindingComponent(mgr);
  if (!mActive) {
    ReleaseRequest(mgr, mPathRequest);
    x2f7_ = false;
    mSearched = false;
    mMoveDirection = CVector3f(0.f, 0.f, 0.f);
    mMoveSpeed = 0.f;
    mLastMoveSpeed = 0.f;
    mNavigation.SetLocomotionMode(SupportsForwardLocomotion(mgr) ? CPathFindNavigation::kLM_Forward
                                                                 : CPathFindNavigation::kLM_Directional);
    mNavigation.SetFaceTarget(kInvalidUniqueId);
    mNavigation.SetPathTargetId(kInvalidUniqueId);
    mNavigation.SetLandTargetPosition(rstl::optional_object< CVector3f >());
    pathFind.SetLongestLookAhead(Logic().GetCommonData().xc_);
    GetSteeringComponent(mgr)->ClearMaxSpeed(mgr);
    mMaxSpeedOverride.clear();
    mMaxSpeedAnimationOverride.clear();
    RestoreDefaultDirectionalLocoTurnToFaceTargetTreshold();
  }
  mNavigation.PathFind(mgr, EFSMStateMsg(mActive ? 0 : 2), 0.f, pathFind);
  pathFind.SetIsPathFinding(mActive);
}

ICreatureNavigationLogic* CCreatureNavigateBehaviorGOC::CurrentNavLogic() const {
  return mLogics[mLogic].get();
}

EPathSearchResult
CCreatureNavigateBehaviorGOC::TryPathSearchInternal(CStateManager& mgr, const EAITaskScheduling scheduling,
                                                    const EAITaskType type,
                                                    rstl::optional_object< CAITaskRequest >& request) {
  if (!mTargetPosition.valid()) {
    return kPSR_NoDestPoint;
  }
  if (scheduling == kAITS_Soon && request.valid() && !request->IsExpired(mgr) && !request->TryExecute(mgr)) {
    mgr.GameInstanceState()->AITaskMgr(mgr).UpdateRequestToUseNextAvailableFrame(mgr, type, *request);
  }
  if (!request.valid() || request->IsExpired(mgr)) {
    float shortest = 0.f;
    if (scheduling == kAITS_Later) {
      shortest = 0.25f;
      if (!mSearched && GetPathfindingComponent(mgr)->GetSearch()->GetWayPoints().size() < 3 &&
          GetDistanceToTargetPositionSquared() <= 225.f) {
        shortest = 0.f;
      }
    }
    const float longest = scheduling == kAITS_Later ? 0.4f : 0.15f;
    CAITaskManager& tasks = mgr.GameInstanceState()->AITaskMgr(mgr);
    request =
        tasks.RequestTimeRange(GetPathfindingComponent(mgr)->EntityGOC()->GetUniqueId(), mgr, type, shortest, longest);
  }
  return request.valid() && request->TryExecute(mgr) ? RunPathSearch(mgr) : kPSR_None;
}

CPathFindPointSearch::EResult CCreatureNavigateBehaviorGOC::RunPointPathSearch(CStateManager& mgr) {
  if (!mTargetPosition.valid()) {
    return CPathFindPointSearch::kR_NotConnected;
  }
  const CPathFindGOC& pathFind = *GetPathfindingComponent(mgr);
  CPathFindPointSearch* const search = pathFind.GetPointSearch();
  if (search == nullptr) {
    return CPathFindPointSearch::kR_NotConnected;
  }
  search->ClearWayPoints();
  CPathFindPointSearch::EResult result = CPathFindPointSearch::kR_NotConnected;
  int from = -1;
  const CPathFindPointSearchFilter filter(Properties< SLdrCreatureNavigateBehavior >().x3c_, 0,
                                          CPathFindPointSearchFilter::TPathPointFlags(0xffff), -1);
  if (search->FindClosestPhysicalPoint(pathFind.GetTranslation(), from, filter) == CPathFindPointSearch::kR_Success) {
    int to = -1;
    if (search->FindClosestPhysicalPoint(*mTargetPosition, to, filter) == CPathFindPointSearch::kR_Success &&
        AreaOf(*search).PointPathExists(from, to)) {
      const NPathFindPoint::CPFPoint& source = AreaOf(*search).GetPoint(from);
      result = search->Search(source, AreaOf(*search).GetPoint(to));
      Logic().AdjustPath(mgr);
    }
  }
  x2f7_ = result == CPathFindPointSearch::kR_Success;
  mSearched = true;
  return result;
}

void CCreatureNavigateBehaviorGOC::SetMovementConstraintFlagsIfNeeded(CStateManager& mgr, const uint flags) {
  if (MovesByAnimation(mgr)) {
    GetAnimationControllerComponent(mgr)->MovementHandler().SetFlags(CAnimationMovementHandler::TMovementFlags(flags));
  }
}

void CCreatureNavigateBehaviorGOC::OverrideAdjustPathFunctor(CStateManager& mgr,
                                                             const TFunctorR< void, void* const >& callback) {
  GetPathfindingComponent(mgr)->GetSearch()->SetAdjustPathHeights(callback);
}

void CCreatureNavigateBehaviorGOC::RestoreAdjustPathFunctor(CStateManager& mgr) {
  GetPathfindingComponent(mgr)->GetSearch()->SetAdjustPathHeights({this, &CCreatureNavigateBehaviorGOC::AdjustPath});
}

void CCreatureNavigateBehaviorGOC::UpdatePathFind(CStateManager& mgr, const EFSMStateMsg msg, const float dt) {
  if (mLastPathFindFrame != mgr.GetFrameCount()) {
    mLastPathFindFrame = mgr.GetFrameCount();
    mNavigation.SetTurnSpeed(
        CRelAngle::FromDegrees(GetAnimationControllerComponent(mgr)->GetAnimationController().GetTurnSpeed()));
    mNavigation.PathFind(mgr, msg, dt, *GetPathfindingComponent(mgr));
  }
}

float CCreatureNavigateBehaviorGOC::GetSeparationMaxSpeedMultiplier() const {
  const SLdrCommonNavigationData& data = Logic().GetCommonData();
  return data.x32_ ? data.x24_ + 1.f : 1.f;
}

float CCreatureNavigateBehaviorGOC::CalculateTurnAnimScaling(const CStateManager& mgr, const int anim,
                                                             const NCreaturePasDefs::EAnimationState state) const {
  const CPathFindSearch::TPoints& points = GetPathfindingComponent(mgr)->GetSearch()->GetWayPoints();
  const CVector3f position = EntityGOC()->Placement().mTranslation;
  const bool tooClose = NCreatureNavigate::PointsTooCloseForTurn(points[0].GetPointWR(), points[1].GetPointWR());
  const CVector3f next = points[tooClose ? 2 : 1].GetPointWR();
  const CVector3f toNext = next - position;
  const CTransform4f xf = EntityGOC()->Placement().mTransform;
  float angle;
  bool signedAngle = false;
  if (int(state) == skAnimState_SkidTurn) {
    angle = CVector3f::GetAngleDiff(FacingOf(xf), toNext);
    const int after = tooClose ? 3 : 2;
    if (angle < 1.5707964f && after < points.size()) {
      const CVector3f toAfter = points[after].GetPointWR() - next;
      const float turn = CVector3f::GetAngleDiff(toAfter, toNext);
      angle = toNext.GetZ() * toAfter.GetX() + toNext.GetY() * toAfter.GetY() - toNext.GetX() * toAfter.GetZ() < 0.f
                  ? -turn
                  : turn;
      signedAngle = true;
    }
  } else if (int(state) == skAnimState_ActiveTurn) {
    angle = CVector3f::GetAngleDiff(FacingOf(xf), toNext);
  } else {
    return 1.f;
  }
  if (!signedAngle && CVector3f::Dot(SideOf(xf), toNext) < 0.f) {
    angle = -angle;
  }
  CCoordsNoScale buffer;
  if (const CCoordsNoScale* const movement =
          GetAnimationControllerProxy(mgr)->GetAnimationData().GetAverageMovement(anim, &buffer)) {
    float turn;
    if (TurnOf(xf, *movement, angle, turn)) {
      return (angle * 57.295776f - turn) / turn + 1.f;
    }
  }
  return 1.f;
}

float CCreatureNavigateBehaviorGOC::CalculateAnimSpeedScaling(const CStateManager& mgr, const int anim) const {
  const CChar& character = GetAnimationControllerProxy(mgr)->GetAnimationData();
  return mMoveSpeed / character.GetAverageVelocity(
                          anim, &GetAnimationControllerComponent(mgr)->GetAnimationController().GetGridParameters());
}

void CCreatureNavigateBehaviorGOC::CalculateApproachAnimScaling(const CStateManager& mgr, const int anim, float& scale,
                                                                float& rotationScale) const {
  const CPathFindSearch::TPoints& points = GetPathfindingComponent(mgr)->GetSearch()->GetWayPoints();
  CCoordsNoScale buffer;
  const CCoordsNoScale* const movement =
      GetAnimationControllerProxy(mgr)->GetAnimationData().GetAverageMovement(anim, &buffer);
  if (movement == nullptr) {
    return;
  }
  const float length = movement->GetTranslation().GetZ();
  if (close_enough(length, 0.f)) {
    return;
  }
  const CVector3f end = points[points.size() - 1].GetPointWR();
  const CTransform4f xf = EntityGOC()->Placement().mTransform;
  const CVector3f toEnd = end - PlaceOf(xf);
  scale = toEnd.Magnitude() / length;
  const CGameObjectComponent* const target = mgr.GetObjectManager().GetComponentById(GetOrientationTarget(mgr));
  if (target == nullptr || target->EntityGOC() == nullptr) {
    return;
  }
  const CVector3f targetPosition = target->EntityGOC()->Placement().mTranslation;
  const CVector3f arriving = CVector3f(toEnd.GetX(), 0.f, toEnd.GetZ()).AsNormalizedOrZero();
  const CVector3f wanted =
      CVector3f(targetPosition.GetX() - end.GetX(), 0.f, targetPosition.GetZ() - end.GetZ()).AsNormalizedOrZero();
  const float side =
      wanted.GetX() * arriving.GetZ() + wanted.GetY() * arriving.GetY() - wanted.GetZ() * arriving.GetX();
  float angle = Degrees(CVector3f::GetAngleDiff(arriving, wanted));
  if (!(side >= 0.f)) {
    angle = -angle;
  }
  float turn;
  if (TurnOf(xf, *movement, angle, turn)) {
    rotationScale += (angle - turn) / turn;
  }
}

void CCreatureNavigateBehaviorGOC::ForwardLocomotion_External(const EFSMStateMsg msg) {
  switch (int(msg)) {
  case 0:
    x2f4_ = true;
    break;
  case 2:
    x2f4_ = false;
    break;
  }
}

void CCreatureNavigateBehaviorGOC::DirectionalLocomotion_Internal(CStateManager& mgr, const EFSMStateMsg msg,
                                                                  const CFSMProperties& properties, const float dt) {
  switch (int(msg)) {
  case 0:
    x2f4_ = true;
    SetMovementConstraintFlagsIfNeeded(mgr, CAnimationMovementHandler::skMovementFlagsStopTranslation.GetBits());
    if (mTimeSinceDirectionalLocomotion < 0.1f) {
      GetAnimationControllerComponent(mgr)->AnimationController().SetAnimPlaybackParmsFunctor(
          {this, &CCreatureNavigateBehaviorGOC::UpdateDirectionalLocomotionAnimationPlaybackParms});
    } else {
      mTurnDirection = mNavigation.GetMoveDirection();
    }
    mTimeSinceDirectionalLocomotion = 0.f;
    break;
  case 1:
    mTimeSinceDirectionalLocomotion = 0.f;
    break;
  case 2: {
    if (!x2f5_) {
      x2f4_ = false;
      SetMovementConstraintFlagsIfNeeded(mgr, CAnimationMovementHandler::skMovementFlagsNone.GetBits());
    }
    CAnimationController& controller = GetAnimationControllerProxy(mgr)->GetController();
    const rstl::optional_object< double > phase = controller.GetChar().GetRightMostAnimationPhase(false);
    mDirectionalAnimationTime =
        phase.valid()
            ? controller.GetChar().GetAnimationDuration(controller.GetCurrentAnim(), &controller.GetGridParameters()) *
                  float(*phase)
            : 0.f;
    controller.SetAnimPlaybackParmsFunctor(CAnimationController::TAnimPlaybackParmsFunctor());
    break;
  }
  }
}

void CCreatureNavigateBehaviorGOC::UpdateDirectionalLocomotionAnimationPlaybackParms(CStateManager& mgr,
                                                                                     CAnimPlaybackParms& parms) {
  parms.SetTimeOffset(mDirectionalAnimationTime);
  GetAnimationControllerComponent(mgr)->AnimationController().SetAnimPlaybackParmsFunctor(
      CAnimationController::TAnimPlaybackParmsFunctor());
}

const rstl::optional_object< CVector3f > CCreatureNavigateBehaviorGOC::GetDesiredFaceDir(const CStateManager& mgr,
                                                                                         const float dt) const {
  if (x2f7_ && !IsPathOver(mgr)) {
    if (!close_enough(mNavigation.GetFaceDirection(), CVector3f::skZeroVector, skTolerance) &&
        close_enough(mNavigation.GetMoveDirection(), CVector3f::skZeroVector, skTolerance)) {
      return mNavigation.GetFaceDirection();
    }
    if (mNavigation.GetLocomotionMode() == CPathFindNavigation::kLM_Directional && !mNavigation.IsAtJump()) {
      const CGameObjectComponent* const target = mgr.GetObjectManager().GetComponentById(mNavigation.GetFaceTarget());
      if (target != nullptr && target->EntityGOC() != nullptr) {
        return NActorTargeting::GetDesiredFaceTargetDir(mgr, *target->EntityGOC(), *EntityGOC(), dt);
      }
    }
  }
  return rstl::optional_object< CVector3f >();
}

const CRelAngle CCreatureNavigateBehaviorGOC::GetTurnThreshold(const CStateManager& mgr) const {
  return mDirectionalLocoTurnToFaceTargetThreshold;
}

TUniqueId CCreatureNavigateBehaviorGOC::GetOrientationTarget(const CStateManager& mgr) const {
  const CGameObjectComponent* const target = mgr.GetObjectManager().GetComponentById(mNavigation.GetFaceTarget());
  return target != nullptr && target->EntityGOC() != nullptr ? target->EntityGOC()->GetUniqueId()
                                                             : TUniqueId(kInvalidUniqueId);
}

float CCreatureNavigateBehaviorGOC::GetDistanceToTargetPositionSquared() const {
  return mTargetPosition.valid() ? (*mTargetPosition - EntityGOC()->Placement().mTranslation).MagSquared()
                                 : __FLT_MAX__;
}

void CCreatureNavigateBehaviorGOC::SetTargetPosition(const CVector3f& position) {
  mTargetPosition = position;
  if (skSamePlaceSquared < (*mTargetPosition - mNavigation.GetDestination()).MagSquared() ||
      close_enough(mNavigation.GetDestination(), CVector3f::skZeroVector, skTolerance)) {
    mSearched = false;
  }
  mDestinationEntityId = kInvalidUniqueId;
}

void CCreatureNavigateBehaviorGOC::SetPinDestinationToTargetEntityId(CStateManager& mgr, const TUniqueId& id) {
  mDestinationEntityId = id;
  GetPathfindingComponent(mgr)->GetSearch()->SetObstructionTarget(mDestinationEntityId);
}

void CCreatureNavigateBehaviorGOC::TryOverrideFinalPointPosition(CStateManager& mgr, const CVector3f& position) {
  CPathFindSearch::TPoints& points = GetPathfindingComponent(mgr)->GetSearch()->WayPoints();
  if (points.size() != 0 && points.size() <= 2) {
    points[points.size() - 1].SetPointWR(position);
  }
}

void CCreatureNavigateBehaviorGOC::OverrideFinalPointPosition(CStateManager& mgr, const CVector3f& position) {
  CPathFindSearch::TPoints& points = GetPathfindingComponent(mgr)->GetSearch()->WayPoints();
  if (points.size() != 0) {
    points[points.size() - 1].SetPointWR(position);
  }
}

void CCreatureNavigateBehaviorGOC::TryPathSearchFromFSM(CStateManager& mgr) {
  mPathSearchResult = -1;
  mPointSearchResult = -1;
  if (Logic().ShouldUsePathFind()) {
    mExternalPathOver = false;
    mPathSearchResult = TryPathSearchInternal(mgr, kAITS_Soon, EAITaskType(1), mScriptedPathRequest);
  } else if (Logic().ShouldUsePointSearch()) {
    mPointSearchResult = RunPointPathSearch(mgr);
  }
}

void CCreatureNavigateBehaviorGOC::SetExternalPathOver(CStateManager& mgr, const bool over) {
  if (over) {
    ReleaseRequest(mgr, mPathRequest);
  }
  mExternalPathOver = over;
}

EPathSearchResult CCreatureNavigateBehaviorGOC::RunPathSearch(CStateManager& mgr) {
  if (!mTargetPosition.valid()) {
    return kPSR_NoDestPoint;
  }
  CPathFindGOC& pathFind = *GetPathfindingComponent(mgr);
  if (!TargetAreaCheck(mgr)) {
    pathFind.GetSearch()->NotifyTargetAreaNotValid();
    return kPSR_NoDestPoint;
  }
  mNavigation.SetDestination(*mTargetPosition);
  mNavigation.SetPathTargetId(mDestinationEntityId);
  mNavigation.TryPathFind(mgr, pathFind);
  const EPathSearchResult result = pathFind.GetSearch()->GetResult();
  mPathRequest.clear();
  x2f7_ = result == kPSR_Success;
  mSearched = true;
  return result;
}

void CCreatureNavigateBehaviorGOC::RequestUpdatedPath(CStateManager& mgr) {
  if (Logic().ShouldUsePathFind()) {
    const CPathFindGOC& pathFind = *GetPathfindingComponent(mgr);
    if (mActive && !mNavigation.IsAtJump() && !Logic().IsJumping() && !mNavigation.IsChangingAreas(mgr, pathFind)) {
      ReleaseRequest(mgr, mPathRequest);
      mPathRequest = mgr.GameInstanceState()->AITaskMgr(mgr).RequestTimeRange(pathFind.EntityGOC()->GetUniqueId(), mgr,
                                                                              kAITT_PathFindArea, 0.f, 0.15f);
      if (mPathRequest->TryExecute(mgr)) {
        RunPathSearch(mgr);
      }
    }
  }
}

float CCreatureNavigateBehaviorGOC::GetMaxSpeed(const CStateManager& mgr) const {
  return Logic().GetMaxSpeed(mgr);
}

bool CCreatureNavigateBehaviorGOC::TargetAreaCheck(CStateManager& mgr) const {
  for (const TFunctorR< const bool, CStateManager& >& check : mTargetAreaChecks) {
    if (!check(mgr)) {
      return false;
    }
  }
  return true;
}

bool CCreatureNavigateBehaviorGOC::SupportsForwardLocomotion(const CStateManager& mgr) const {
  return GetPathfindingComponent(mgr)->GetSearch()->IsInAir() ? mHasAirAnimations : mHasGroundAnimations;
}

void CCreatureNavigateBehaviorGOC::UpdateLocomotionStateOverrideFunctor(CStateManager& mgr, const EFSMStateMsg msg) {
  GetAnimationControllerComponent(mgr)->AnimationController().LocomotionState().ChooseLocomotionStateFunctorUpdate(
      msg, mOverrideLocomotion);
}

void CCreatureNavigateBehaviorGOC::UpdateLocomotionStateOverrideFunctor(CStateManager& mgr) {
  UpdateLocomotionStateOverrideFunctor(mgr, EFSMStateMsg(1));
}

CAnimCtrlState_Locomotion::ELocoState
CCreatureNavigateBehaviorGOC::CallLocomotionStateOverrideFunctor(const CStateManager& mgr) const {
  return mOverrideLocomotion ? mOverrideLocomotion(mgr, 0.f) : CAnimCtrlState_Locomotion::kLS_Walk;
}

int CCreatureNavigateBehaviorGOC::GetLedgeAssistStepUpHeight() const {
  return Logic().GetLedgeAssistStepUpHeight();
}

void CCreatureNavigateBehaviorGOC::SetLocomotionMode(CStateManager& mgr, CPathFindNavigation::ELocomotionMode mode) {
  if (mode == CPathFindNavigation::kLM_Directional) {
    mode = mSupportsDirectionalLocomotion ? CPathFindNavigation::kLM_Directional : CPathFindNavigation::kLM_Forward;
  } else if (mode == CPathFindNavigation::kLM_Forward) {
    mode = SupportsForwardLocomotion(mgr) ? CPathFindNavigation::kLM_Forward : CPathFindNavigation::kLM_Directional;
  }
  const SLdrCommonNavigationData& data = Logic().GetCommonData();
  mNavigation.SetLocomotionMode(mode);
  const float longest = mode != CPathFindNavigation::kLM_Forward ? data.x10_ : data.xc_;
  GetPathfindingComponent(mgr)->SetLongestLookAhead(longest);
  if (mode == CPathFindNavigation::kLM_Forward) {
    mNavigation.SetFaceTarget(kInvalidUniqueId);
    mNavigation.SetIsAtFirstWaypoint();
  }
}

void CCreatureNavigateBehaviorGOC::SetOrientationTarget(const TUniqueId& id) {
  mNavigation.SetFaceTarget(id);
}

// Speeding up first, then at the highest speed.
float CCreatureNavigateBehaviorGOC::CalculateTimeToMoveDistance(const CStateManager& mgr,
                                                                const CPathFindNavigation::ELocomotionMode mode,
                                                                const float distance) const {
  const SLdrCommonNavigationData& data = Logic().GetCommonData();
  const float acceleration = mode == CPathFindNavigation::kLM_Directional ? data.x18_ : data.x14_;
  const float speed = mMoveSpeed;
  const float time = (Logic().GetMaxSpeed(mgr) - speed) / acceleration;
  const float covered = speed * time + acceleration * 0.5f * (time * time);
  if (distance <= covered) {
    return (FastSqrtF((acceleration + acceleration) * distance + speed * speed) - speed) / acceleration;
  }
  return time + (distance - covered) / Logic().GetMaxSpeed(mgr);
}

void CCreatureNavigateBehaviorGOC::ConnectCustomSteeringUpdate(const TCustomSteeringUpdate& callback) {
  mCustomSteeringUpdate = callback;
}

bool CCreatureNavigateBehaviorGOC::HasCustomSteeringUpdate() const {
  return bool(mCustomSteeringUpdate);
}

void CCreatureNavigateBehaviorGOC::ConnectTargetAreaCheck(const TTargetAreaCheckCallback& callback) {
  rstl::reserve_more(mTargetAreaChecks, 1);
  mTargetAreaChecks.push_back(callback);
}

// Whether it can slide and go back where it came from.
bool CCreatureNavigateBehaviorGOC::ShouldSkidReverse(CStateManager& mgr) const {
  const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(EntityGOC()->GetArea()->GetId());
  if (!area) {
    return false;
  }
  const CPathFindGOC& pathFind = *GetPathfindingComponent(mgr);
  const CPathFindSearch::TPoints& points = pathFind.GetSearch()->GetWayPoints();
  if (points.size() <= 1) {
    return false;
  }
  const CVector3f position = EntityGOC()->Placement().mTranslation;
  const bool tooClose = NCreatureNavigate::PointsTooCloseForTurn(points[0].GetPointWR(), points[1].GetPointWR());
  if (tooClose && points.size() <= 2) {
    return false;
  }
  const CVector3f toNext = points[tooClose ? 2 : 1].GetPointWR() - position;
  if (!toNext.IsNormalizable()) {
    return false;
  }
  const CTransform4f& xf = EntityGOC()->Placement().mTransform;
  const CVector3f facing = FacingOf(xf);
  const float angle = Degrees(CVector3f::GetAngleDiff(facing, toNext));
  if (angle < skMinReverseAngle) {
    return false;
  }
  const float distance = Logic().GetCommonData().x2c_;
  if (pathFind.GetSearch()
          ->NavMeshRayCast(PlaceOf(xf), CUnitVector3f(facing.GetX(), facing.GetY(), facing.GetZ()), distance, distance,
                           1u)
          .mHit) {
    return false;
  }
  const int side = CVector3f::Dot(SideOf(EntityGOC()->Placement().mTransform), toNext) < 0.f ? 2 : 1;
  const CPASAnimParmData parameters =
      TurnParameters(side, angle,
                     GetAnimationControllerComponent(mgr)->GetAnimationController().GetLocomotionState().GetState());
  const CChar& character = GetAnimationControllerProxy(mgr)->GetAnimationData();
  const int anim = character.FindBestPASAnimation(parameters, area->Random(), -1).second;
  if (anim == -1) {
    return false;
  }
  CCoordsNoScale buffer;
  const CCoordsNoScale* const movement = character.GetAverageMovement(anim, &buffer);
  // The game doesn't turn the movement with the creature.
  return movement != nullptr &&
         pathFind.GetSearch()->NearlyOnPath(position + movement->GetTranslation(), 1.f) == kPSR_Success;
}

CCreatureMovementGOC* CCreatureNavigateBehaviorGOC::GetMovementComponent(const CStateManager& mgr) const {
  return const_cast< CCreatureMovementGOC* >(
      CCreatureMovementGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(x8c_)));
}

void CCreatureNavigateBehaviorGOC::ConnectOverrideLocomotionFunctor(const TOverrideLocomotionCallback& callback) {
  mOverrideLocomotion = callback;
}

COMPONENT_CONSTRUCT(CCreatureNavigateBehaviorGOC)
COMPONENT_SIZE(CCreatureNavigateBehaviorGOC)
