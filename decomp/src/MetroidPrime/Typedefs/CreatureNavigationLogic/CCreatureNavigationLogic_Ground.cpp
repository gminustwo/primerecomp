#include "MetroidPrime/Typedefs/CreatureNavigationLogic/CCreatureNavigationLogic_Ground.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Math/FastSqrt.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CAnimationController.hpp"
#include "MetroidPrime/CAnimationControllerProxy.hpp"
#include "MetroidPrime/CAnimationMovementHandler.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureCollisionAvoidanceGOC.hpp"
#include "MetroidPrime/Components/CCreatureDeployActionBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureMovementGOC.hpp"
#include "MetroidPrime/Components/CCreatureNavigateBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureTurnBehaviorGOC.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/CPathFindGOC.hpp"
#include "MetroidPrime/Components/CSteeringGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NActorMovement.hpp"
#include "MetroidPrime/NActorTargeting.hpp"
#include "MetroidPrime/NCreatureNavigate.hpp"
#include "MetroidPrime/PathFinding/CPFArea.hpp"
#include "MetroidPrime/PathFinding/CPFAreaManager.hpp"
#include "MetroidPrime/PathFinding/CPFRegion.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"

extern "C" double asin(double);


// Of the way point, or else of the one before or after it, but not the last. The name is a guess.
static inline const CPFRegion* GetRegionNear(const CPathFindSearch::TPoints& points, int index) {
  const CPFRegion* region = points[index].GetRegion();
  if (region == nullptr) {
    region = points[index - 1].GetRegion();
    if (region == nullptr && index + 1 < points.size() - 1) {
      region = points[index + 1].GetRegion();
    }
  }
  return region;
}

CCreatureNavigationLogic_Ground::CCreatureNavigationLogic_Ground(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureNavigationLogic(properties)
, mOwnerId(kInvalidUniqueId)
, mCollisionAvoidanceId(kInvalidUniqueId)
, mStepUpHeight(-1)
, mJumpState(6)
, x94_(0.f)
, mDeceleration(0.f)
, mJumping(false)
, mSteppingUp(false)
, mAllowCollisionAvoidance(false)
, mSlowingToStop(false) {}

CCreatureNavigationLogic_Ground::~CCreatureNavigationLogic_Ground() {}

TYPEDEF_CLASS_SOURCE(CreatureNavigationLogic_Ground, 0xf32aab92)
TYPEDEF_CLASS_BUILDS(CreatureNavigationLogic_Ground, CreatureNavigationLogic)

bool CCreatureNavigationLogic_Ground::EntityLoaded(CStateManager& mgr, TUniqueId owner) {
  mOwnerId = owner;
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(owner);
  if (const CEntityGOC* const entity = component != nullptr ? component->EntityGOC() : nullptr) {
    mCollisionAvoidanceId = entity->GetFirstComponentByComponentType(EGOComponentType(0x444959ad));
  }
  return true;
}

const CCreatureNavigateBehaviorGOC* CCreatureNavigationLogic_Ground::GetOwner(const CStateManager& mgr) const {
  return CCreatureNavigateBehaviorGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mOwnerId));
}

CCreatureNavigateBehaviorGOC* CCreatureNavigationLogic_Ground::Owner(const CStateManager& mgr) const {
  return const_cast< CCreatureNavigateBehaviorGOC* >(
      CCreatureNavigateBehaviorGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mOwnerId)));
}

const CEntityGOC* CCreatureNavigationLogic_Ground::GetEntityGOC(const CStateManager& mgr) const {
  return GetOwner(mgr)->EntityGOC();
}

CEntityGOC* CCreatureNavigationLogic_Ground::EntityGOC(CStateManager& mgr) {
  return GetOwner(mgr)->EntityGOC();
}

const SLdrCommonNavigationData& CCreatureNavigationLogic_Ground::GetCommonData() const {
  return Data().mCommonNavigationData;
}

CAnimationControllerGOC*
CCreatureNavigationLogic_Ground::GetAnimationControllerComponent(const CStateManager& mgr) const {
  return GetOwner(mgr)->GetAnimationControllerComponent(mgr);
}

CAnimationControllerProxy*
CCreatureNavigationLogic_Ground::GetAnimationControllerProxy(const CStateManager& mgr) const {
  return GetOwner(mgr)->GetAnimationControllerProxy(mgr);
}

CDynamicActorCollisionGOC* CCreatureNavigationLogic_Ground::GetPhysicsComponent(const CStateManager& mgr) const {
  return GetOwner(mgr)->GetPhysicsComponent(mgr);
}

CSteeringGOC* CCreatureNavigationLogic_Ground::GetSteeringComponent(const CStateManager& mgr) const {
  return GetOwner(mgr)->GetSteeringComponent(mgr);
}

CCreatureTurnBehaviorGOC* CCreatureNavigationLogic_Ground::GetTurnBehavior(const CStateManager& mgr) const {
  return GetOwner(mgr)->GetTurnBehavior(mgr);
}

CPathFindGOC* CCreatureNavigationLogic_Ground::GetPathfindingComponent(const CStateManager& mgr) const {
  return GetOwner(mgr)->GetPathfindingComponent(mgr);
}

const CCreatureCollisionAvoidanceGOC*
CCreatureNavigationLogic_Ground::GetCreatureCollisionAvoidanceGOC(const CStateManager& mgr) const {
  return CCreatureCollisionAvoidanceGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mCollisionAvoidanceId));
}

void CCreatureNavigationLogic_Ground::Deactivate(CStateManager& mgr) {
  mJumpTarget.clear();
  mObstruction.clear();
  mStepUpHeight = -1;
  mJumpState = 6;
  mJumping = false;
  mSteppingUp = false;
  x94_ = 0.f;
}

void CCreatureNavigationLogic_Ground::Reset(CStateManager& mgr) {
  Deactivate(mgr);
  EndSlowToStop();
}

void CCreatureNavigationLogic_Ground::EndSlowToStop() {
  mSlowingToStop = false;
  mDeceleration = 0.f;
  mStopPosition.clear();
}

float CCreatureNavigationLogic_Ground::GetMaxSpeed(const CStateManager& mgr) const {
  const CCreatureNavigateBehaviorGOC* const owner = GetOwner(mgr);
  const SLdrCommonNavigationData& data = Data().mCommonNavigationData;
  float speed;
  if (!data.x30_) {
    speed = owner->GetLocomotionMode() != 0 ? data.x8_ : data.x4_;
  } else if (owner->GetMaxSpeedOverride().valid() && *owner->GetMaxSpeedOverride() != -1.f) {
    speed = *owner->GetMaxSpeedOverride();
  } else if (const rstl::optional_object< float > animation = GetMaxSpeedFromAnimation(mgr);
             animation.valid()) {
    speed = *animation;
  } else {
    speed = owner->GetLocomotionMode() != 0 ? data.x8_ : data.x4_;
  }
  return speed - owner->GetMaxSpeedLimit() >= 0.f ? owner->GetMaxSpeedLimit() : speed;
}

rstl::optional_object< float >
CCreatureNavigationLogic_Ground::GetMaxSpeedFromAnimation(const CStateManager& mgr) const {
  const CCreatureNavigateBehaviorGOC* const owner = GetOwner(mgr);
  const rstl::optional_object< NCreaturePasDefs::ELocomotionAnimation >& wanted = owner->GetMaxSpeedAnimationOverride();
  if (wanted.valid() && int(*wanted) != -1) {
    const CAnimCtrlState_Locomotion::CTimeScaledLocoAnimInfo& info =
        GetAnimationControllerComponent(mgr)->GetAnimationController().GetLocomotionState().GetTimeScaledInfo();
    const float speeds[] = {info.mWalkSpeed, info.mJogSpeed, info.mRunSpeed, info.mSprintSpeed};
    for (int i = wanted.valid() ? int(*wanted) : -1; i > 0; --i) {
      if (speeds[i - 1] > 0.f) {
        return speeds[i - 1];
      }
    }
  }
  const float speed =
      GetAnimationControllerComponent(mgr)->GetAnimationController().GetLocomotionState().GetMaxNonScaledSpeed();
  if (speed > 0.f) {
    return speed;
  }
  return rstl::optional_object< float >();
}

bool CCreatureNavigationLogic_Ground::ShouldWait(const CStateManager& mgr) const {
  return GetOwner(mgr)->IsWaiting();
}

bool CCreatureNavigationLogic_Ground::AllowCollisionAvoidance(const CStateManager& mgr) const {
  if (!mAllowCollisionAvoidance) {
    return false;
  }
  const CCreatureNavigateBehaviorGOC* const owner = GetOwner(mgr);
  return owner->IsActive() && !close_enough(owner->GetSteeringDirection(), CVector3f::skZeroVector, 0.0001f);
}

CVector3f CCreatureNavigationLogic_Ground::GetPreferredVelocity(const CStateManager& mgr) const {
  CVector3f direction, facing;
  float speed = 0.f;
  GetDesiredLocomotion(mgr, direction, speed, facing);
  return direction * speed;
}

void CCreatureNavigationLogic_Ground::GetDesiredLocomotion(const CStateManager& mgr, CVector3f& direction, float& speed,
                                                           CVector3f& facing) const {
  const CCreatureNavigateBehaviorGOC* const owner = GetOwner(mgr);
  direction = owner->GetSteeringDirection();
  speed = close_enough(direction, CVector3f::skZeroVector, 0.0001f) ? 0.f : CCreatureNavigationLogic_Ground::GetMaxSpeed(mgr);
  facing = owner->GetFacingDirection();
}

bool CCreatureNavigationLogic_Ground::ShouldChangeMovementContext(const CStateManager& mgr) const {
  const CCreatureNavigateBehaviorGOC* const owner = GetOwner(mgr);
  const int wanted = owner->GetDesiredMovementContext();
  const CCreatureMovementGOC* const movement = owner->GetMovementComponent(mgr);
  return wanted != -1 && movement->GetMovementContext() != wanted;
}

void CCreatureNavigationLogic_Ground::AreaEntitiesLoaded(CStateManager& mgr) {}

void CCreatureNavigationLogic_Ground::ConnectFunctors(CStateManager& mgr) {}

void CCreatureNavigationLogic_Ground::DisconnectFunctors(CStateManager& mgr) {}

void CCreatureNavigationLogic_Ground::Think(CStateManager& mgr, float dt) {}

void CCreatureNavigationLogic_Ground::ConnectFSM(CFiniteStateMachineInstance& fsm) {}

bool CCreatureNavigationLogic_Ground::ShouldUsePathFind() const {
  return true;
}

bool CCreatureNavigationLogic_Ground::ShouldUsePointSearch() const {
  return false;
}

bool CCreatureNavigationLogic_Ground::IsJumping() const {
  return mJumping;
}

bool CCreatureNavigationLogic_Ground::ShouldLedgeAssist() const {
  return mStepUpHeight != -1;
}

bool CCreatureNavigationLogic_Ground::IsSteppingUp() const {
  return mSteppingUp;
}

int CCreatureNavigationLogic_Ground::GetLedgeAssistStepUpHeight() const {
  return mStepUpHeight;
}

bool CCreatureNavigationLogic_Ground::AllowActiveTurns() const {
  return Data().x4f_;
}

bool CCreatureNavigationLogic_Ground::AllowSkidTurns() const {
  return Data().x50_;
}

void CCreatureNavigationLogic_Ground::ActiveTurn(CStateManager& mgr, EFSMStateMsg msg,
                                                 const CFSMProperties& properties, float dt) {}

void CCreatureNavigationLogic_Ground::SkidTurn(CStateManager& mgr, EFSMStateMsg msg,
                                               const CFSMProperties& properties, float dt) {}

void CCreatureNavigationLogic_Ground::ForwardLocomotionApproach(CStateManager& mgr, EFSMStateMsg msg,
                                                                const CFSMProperties& properties, float dt) {}

void CCreatureNavigationLogic_Ground::ResetLedgeAssist() {
  mStepUpHeight = -1;
}

void CCreatureNavigationLogic_Ground::Activate(CStateManager& mgr) {
  CVector3f velocity = NActorMovement::GetVelocityFlat(mgr, *GetEntityGOC(mgr));
  CCreatureNavigateBehaviorGOC* const owner = Owner(mgr);
  if (owner->GetLocomotionMode() == CPathFindNavigation::kLM_Forward) {
    const CTransform4f& xf = GetEntityGOC(mgr)->Placement().mTransform;
    CVector3f forward(xf.Get(0, 2), 0.f, xf.Get(2, 2));
    forward.NormalizeOrZero();
    velocity = forward * CVector3f::Dot(velocity, forward);
  }
  owner->SetMoveDirection(velocity);
  GetPathfindingComponent(mgr)->GetSearch()->SetMaxStepUp(Data().x48_);
  const CVector3f direction = owner->GetMoveDirection();
  owner->SetMoveSpeed(direction.Magnitude());
}

void CCreatureNavigationLogic_Ground::IssueJumpRequest(CStateManager& mgr, const CVector3f& target) {
  if (mJumping) {
    return;
  }
  const float height = Data().x3c_;
  const CJumpParameters parameters(height, GetPhysicsComponent(mgr)->GetGravitationalAcceleration());
  GetAnimationControllerProxy(mgr)->GetController().JumpState().RequestJump(CAnimCtrlState_Jump::CJumpData(
      target, parameters, CAnimCtrlState_Jump::kJS_Launch, CAnimCtrlState_Jump::kJF_TakeOff));
  mJumpTarget = target;
  Owner(mgr)->CancelPathFindRequest(mgr);
}

bool CCreatureNavigationLogic_Ground::ShouldJump(const CStateManager& mgr) const {
  const CAnimationController& controller = GetAnimationControllerProxy(mgr)->GetController();
  return mJumpTarget.valid() && !controller.IsBelowFullPlaybackRate() && controller.GetJumpState().HasRequest();
}

void CCreatureNavigationLogic_Ground::IssueClearObstructionRequest(CStateManager& mgr, const CPathPoint& point) {
  mObstruction = point;
  Owner(mgr)->CancelPathFindRequest(mgr);
}

bool CCreatureNavigationLogic_Ground::ShouldClearObstruction(const CStateManager& mgr) const {
  if (!mObstruction.valid()) {
    return false;
  }
  const CPathFindGOC* const pathFind = GetPathfindingComponent(mgr);
  const CPathFindSearch& search = *pathFind->GetSearch();
  return search.ShouldClearObstruction(GetEntityGOC(mgr)->Placement().mTranslation,
                                       pathFind->GetNavigationParameters().x30_, search.GetObstructions());
}

void CCreatureNavigationLogic_Ground::CheckForLedgeAssist(const CStateManager& mgr, float dt) {
  mStepUpHeight = -1;
  const CDynamicActorCollisionGOC* const physics = GetPhysicsComponent(mgr);
  const CPhysicsObject* const object = physics->GetPhysicsObject(mgr);
  if (object == nullptr) {
    return;
  }
  float height;
  if (Data().x4d_) {
    // Looks ahead, and does nothing with it.
    CTransform4f xf = object->GetTransform();
    xf.MakeUpright();
    CVector3f direction = GetSteeringComponent(mgr)->GetSteering();
    if (!direction.IsNormalizable()) {
      direction = xf.GetColumn(2);
    }
    direction.NormalizeOrZero();
    physics->GetStepUpDistance();
    height = 0.f;
  } else {
    const float last = object->GetState().GetPreviousTranslation().GetY();
    height = object->GetState().GetTranslation().GetY() - last;
  }
  if (height >= Data().x44_) {
    mStepUpHeight = 2;
  } else if (height >= Data().x40_) {
    mStepUpHeight = 1;
  }
}

void CCreatureNavigationLogic_Ground::CalculateLocomotionVars(const CStateManager& mgr, float dt, CVector3f& direction,
                                                              float& speed, CVector3f& facing) const {
  const CCreatureNavigateBehaviorGOC* const owner = GetOwner(mgr);
  CVector3f wanted, face;
  float wantedSpeed = 0.f;
  GetDesiredLocomotion(mgr, wanted, wantedSpeed, face);
  const bool steers = !close_enough(owner->GetSteeringDirection(), CVector3f::skZeroVector, 0.0001f) &&
                      GetSteeringComponent(mgr)->IsSteeringEnabled();
  if (!steers) {
    direction = CVector3f::skZeroVector;
    speed = 0.f;
    facing = face;
    return;
  }

  const rstl::optional_object< CVector3f > target = owner->GetTargetPosition();
  const CPathFindGOC* const pathFind = GetPathfindingComponent(mgr);
  const float maxSpeed = CCreatureNavigationLogic_Ground::GetMaxSpeed(mgr);
  const CVector3f move = owner->GetMoveDirection();
  const float lastSpeed = owner->GetMoveSpeed();
  CVector3f velocity = wanted * wantedSpeed;
  const rstl::optional_object< CVector3f > avoiding = CalculateCollisionAvoidanceVelocity(mgr, velocity, maxSpeed);
  if (avoiding.valid()) {
    velocity = *avoiding;
    if (close_enough(velocity, CVector3f::skZeroVector, 0.0001f)) {
      wantedSpeed = 0.f;
      wanted = CVector3f::skZeroVector;
    } else {
      wantedSpeed = velocity.Magnitude();
      wanted = velocity * FastReciprocalF(wantedSpeed);
      if (owner->GetLocomotionMode() == CPathFindNavigation::kLM_Forward) {
        face = wanted;
      }
    }
  }

  switch (owner->GetLocomotionMode()) {
  case CPathFindNavigation::kLM_Forward: {
    const float change = Data().mCommonNavigationData.x14_ * dt;
    speed = change < __builtin_fabsf(wantedSpeed - lastSpeed) - 1.1920929e-7f
                ? lastSpeed + (wantedSpeed - lastSpeed >= 0.f ? change : -change)
                : wantedSpeed;
    if (close_enough(wantedSpeed, 0.f)) {
      direction = move.AsNormalizedOrZero() * speed;
    } else {
      direction = wanted * speed;
    }
    break;
  }
  case CPathFindNavigation::kLM_Directional: {
    const CVector3f* start = &move;
    float startSpeed = lastSpeed;
    if (wanted.IsNormalizable() && move.IsNormalizable() &&
        !close_enough(CVector2f(move.GetX(), move.GetZ()), svector2_Identity, 0.0001f)) {
      const CVector2f moveDirection = CVector2f(move.GetX(), move.GetZ()).AsNormalizedOrZero();
      if (moveDirection.GetX() * velocity.GetX() + moveDirection.GetY() * velocity.GetZ() <= -0.7071f) {
        start = &CVector3f::skZeroVector; // it turns back
        startSpeed = 0.f;
      }
    }
    direction = *start;
    speed = startSpeed;
    if (mSlowingToStop) {
      speed = CMath::FastMax(lastSpeed + mDeceleration * dt, 0.5f);
      direction = wanted * speed;
    } else {
      direction += Data().mCommonNavigationData.x18_ * wanted * dt;
      speed = direction.Magnitude();
    }
    if (pathFind->GetSearch()->GetDistanceSquaredToNextJumpStart(GetEntityGOC(mgr)->Placement().mTranslation) <= 1.f ||
        (target.valid() && (GetEntityGOC(mgr)->Placement().mTranslation - *target).MagSquared() <= 1.f) ||
        owner->GetLandTarget().valid()) {
      direction = wanted * speed;
    }
    if (speed > maxSpeed) {
      direction *= maxSpeed / speed;
      speed = maxSpeed;
    }
    break;
  }
  }

  // Not further than to where it jumps, lands or stops.
  const CPathFindSearch& search = *pathFind->GetSearch();
  if (!search.IsInAir() || pathFind->GetNavigationParameters().x34_ || owner->GetLandTarget().valid()) {
    const float toJump = search.GetDistanceSquaredToNextJumpStart(GetEntityGOC(mgr)->Placement().mTranslation);
    const float toTarget = target.valid()
                               ? (GetEntityGOC(mgr)->Placement().mTranslation - *target).MagSquared()
                               : 3.4028235e38f;
    float distanceSquared = CMath::FastMin(toJump, toTarget);
    if (owner->GetLandTarget().valid()) {
      distanceSquared = (GetEntityGOC(mgr)->Placement().mTranslation - *owner->GetLandTarget()).MagSquared();
    }
    if (distanceSquared < speed * dt * (speed * dt)) {
      speed = FastSqrtF(distanceSquared) / dt;
      speed = CMath::FastMax(
          speed,
          GetAnimationControllerProxy(mgr)->GetController().GetLocomotionState().GetTimeScaledInfo().mMinSpeed);
      direction = direction.AsNormalizedOrZero() * speed;
    }
  }
  facing = face;
}

rstl::optional_object< CVector3f >
CCreatureNavigationLogic_Ground::CalculateCollisionAvoidanceVelocity(const CStateManager& mgr,
                                                                     const CVector3f& velocity, float maxSpeed) const {
  if (const CCreatureCollisionAvoidanceGOC* const avoidance = GetCreatureCollisionAvoidanceGOC(mgr)) {
    const CVector2f flat(velocity.GetX(), velocity.GetZ());
    const rstl::optional_object< CVector2f > result =
        avoidance->CalculateCollisionAvoidanceVelocity(mgr, flat, maxSpeed);
    if (result.valid() && !close_enough(flat, *result, 0.0001f)) {
      return CVector3f(result->GetX(), velocity.GetY(), result->GetY());
    }
  }
  return rstl::optional_object< CVector3f >();
}

NCommonFunctors::EUpdateResult CCreatureNavigationLogic_Ground::ProcessSteeringHandler(CStateManager& mgr, float dt) {
  CCreatureNavigateBehaviorGOC* const owner = Owner(mgr);
  if (owner->Getx2f4() || mSteppingUp || owner->Getx2f5() || owner->IsWaiting()) {
    if (!owner->Getx2f7() || owner->IsPathOver(mgr)) {
      owner->SetMovement(CVector3f::skZeroVector, 0.f);
    } else {
      owner->KeepMoveSpeed();
      UpdateSlowToStop(mgr);
      CVector3f direction, facing;
      float speed;
      CalculateLocomotionVars(mgr, dt, direction, speed, facing);
      owner->SetMovement(direction, speed);
      owner->SetMoveFacing(facing);
      if (!owner->HasCustomSteeringUpdate()) {
        const CVector3f steering = owner->GetMoveDirection();
        const CVector3f steeringFacing = owner->GetMoveFacing();
        GetSteeringComponent(mgr)->AddSteeringCommand(steering, steeringFacing, 1.f);
      }
    }
  } else if (mJumping) {
    ProcessJumpMove(mgr);
  } else {
    const CCreatureTurnBehaviorGOC* const turn = GetTurnBehavior(mgr);
    if (turn != nullptr && turn->IsTurning()) {
      owner->UpdatePathFind(mgr, EFSMStateMsg(1), dt);
    }
  }
  return NCommonFunctors::kUR_Done;
}

void CCreatureNavigationLogic_Ground::UpdateSlowToStop(CStateManager& mgr) {
  const CCreatureNavigateBehaviorGOC* const owner = GetOwner(mgr);
  const CPathFindGOC* const pathFind = GetPathfindingComponent(mgr);
  const rstl::optional_object< CVector3f > target = owner->GetTargetPosition();
  if (owner->GetSlowDownTime() > 0.f && !mSlowingToStop && target.valid() && owner->GetMoveSpeed() > 0.f &&
      pathFind->GetSearch()->GetWayPoints().size() == 2) {
    const float speed = owner->GetMoveSpeed();
    const float distance = (*target - owner->EntityGOC()->Placement().mTranslation).Magnitude();
    if (distance < owner->GetSlowDownDistance()) {
      const float time = owner->GetSlowDownTime();
      mDeceleration = (distance - speed * time) / (time * time * 0.5f);
      mStopPosition = target;
      mSlowingToStop = mDeceleration < 0.f;
    }
  }
  if (target.valid() && mSlowingToStop && mStopPosition.valid() && !close_enough(*target, *mStopPosition, 1.f)) {
    EndSlowToStop();
  }
}

void CCreatureNavigationLogic_Ground::ProcessJumpMove(CStateManager& mgr) {
  if (GetAnimationControllerProxy(mgr)->GetController().GetJumpState().GetState() == CAnimCtrlState_Jump::kJS_Launch &&
      mJumpTarget.valid()) {
    const CVector3f& position = GetEntityGOC(mgr)->Placement().mTranslation;
    CVector3f direction(mJumpTarget->GetX() - position.GetX(), 0.f, mJumpTarget->GetZ() - position.GetZ());
    if (direction.IsNormalizable()) {
      direction.Normalize();
      GetSteeringComponent(mgr)->AddSteeringCommand(CVector3f::skZeroVector, direction, 1.f);
    }
  } else if (GetAnimationControllerProxy(mgr)->GetController().GetJumpState().GetState() ==
                 CAnimCtrlState_Jump::kJS_Arc &&
             mJumpTarget.valid()) {
    if (CPhysicsObject* const object = GetPhysicsComponent(mgr)->PhysicsObject(mgr)) {
      const CVector3f& position = GetEntityGOC(mgr)->Placement().mTranslation;
      CVector3f direction(mJumpTarget->GetX() - position.GetX(), 0.f, mJumpTarget->GetZ() - position.GetZ());
      if (direction.IsNormalizable()) {
        direction.Normalize();
        const CVector3f& velocity = object->GetState().GetVelocity();
        if (CVector3f::Dot(velocity, direction) < 0.5f) {
          object->State().SetVelocity(velocity + direction * 0.5f);
        }
      }
    }
  }
}

void CCreatureNavigationLogic_Ground::OnSteeringFinished(CStateManager& mgr, const CVector3f& direction, float dt) {
  CCreatureNavigateBehaviorGOC* const owner = Owner(mgr);
  if (owner->GetLocomotionMode() != CPathFindNavigation::kLM_Directional) {
    owner->SetTurnDirection(direction.AsNormalizedOrZero());
    return;
  }
  if (!Data().mCommonNavigationData.x31_) {
    owner->SetTurnDirection(owner->GetSteeringDirection());
    return;
  }

  const CVector3f last = owner->GetTurnDirection();
  CVector3f next = last;
  const bool isInAir = GetPathfindingComponent(mgr)->GetSearch()->IsInAir();
  if (dt > 0.f && direction.IsNormalizable() && last.IsNormalizable()) {
    const CVector3f wanted = direction.AsNormalized();
    const CQuaternion turn =
        CQuaternion::SafeShortestRotationArcClamped(last, wanted, CRelAngle::FromDegrees(dt * 180.f));
    next = turn == CQuaternion::sNoRotation ? wanted : turn.BuildTransform() * last;
    next = isInAir ? next.AsNormalized() : CVector3f(next.GetX(), 0.f, next.GetZ()).AsNormalizedOrZero();
  }

  const CTransform4f& xf = GetEntityGOC(mgr)->Placement().mTransform;
  const float side = CVector3f::Dot(xf.GetColumn(0), next);
  float angle = CVector2f::GetAngleDiff(CVector2f(xf.Get(0, 2), xf.Get(2, 2)), CVector2f(next.GetX(), next.GetZ()));
  if (!(side >= 0.f)) {
    angle = -angle;
  }
  const float pitch = isInAir ? CRelAngle::FromRadians(float(asin(next.GetY()))).AsDegrees() : 0.f;
  const float yaw = CRelAngle::FromRadians(angle).AsDegrees();
  CAnimationControllerProxy* const proxy = GetAnimationControllerProxy(mgr);
  proxy->GetController().SetGridParameters(CVector2f(yaw, pitch));
  proxy->MasterSlaveGridParametersUpdate(mgr, EFSMStateMsg(1), dt);
  owner->SetTurnDirection(next);
}

void CCreatureNavigationLogic_Ground::AdjustPath(CStateManager& mgr) {
  CPathFindGOC* const pathFind = GetPathfindingComponent(mgr);
  if (pathFind->GetSearch()->IsInAir()) {
    AdjustPathHeightsForAir(mgr);
  } else {
    NCreatureNavigate::DefaultAdjustPathHeightsForTerrain(mgr, *pathFind);
  }
}

void CCreatureNavigationLogic_Ground::AdjustPathHeightsForAir(CStateManager& mgr) {
  const CPathFindGOC* const pathFind = GetPathfindingComponent(mgr);
  // Negative: it keeps to the line between start and target, and jumps go straight up.
  const float above = pathFind->GetNavigationParameters().x1c_;
  const float lineWeight = above >= 0.f ? 0.5f : 1.f;
  CPathFindSearch& search = *pathFind->GetSearch();
  if ((search.GetFlags() & 2) == 0 || !search.IsInAir()) {
    return;
  }
  CPathFindSearch::TPoints& points = search.WayPoints();
  if (points.size() < 2) {
    return;
  }

  // A single point in another area isn't worth going there.
  if (points.size() != 2) {
    for (CPathPoint* it = points.begin() + 1; it < points.end() - 1;) {
      if (it[0].GetArea() != it[-1].GetArea() && it[-1].GetArea() == it[1].GetArea()) {
        it = points.erase(it, it + 1);
      } else {
        ++it;
      }
    }
  }

  const float height = search.GetHeight();
  if (above < 0.f && points.size() > 2) {
    int i = 0;
    do {
      CPathPoint& point = points[i];
      if (point.GetLink() == -1 && !point.IsJump()) {
        ++i;
        continue;
      }
      CPathPoint& next = points[i + 1];
      CVector3f position = point.GetPointWR();
      CVector3f nextPosition = next.GetPointWR();
      if (i == 0) {
        nextPosition.SetY(position.GetY());
        next.SetPointWR(nextPosition);
      } else {
        const float lastY = points[i - 1].GetPointWR().GetY();
        const float change = nextPosition.GetY() - position.GetY();
        const float regionHeight = point.GetRegion() != nullptr ? point.GetRegion()->GetHeight() : height;
        position.SetY(CMath::FastMin(lastY, regionHeight + position.GetY() - search.GetHeight()));
        point.SetPointWR(position);
        nextPosition.SetY(change + position.GetY());
        next.SetPointWR(nextPosition);
      }
      i += 2;
    } while (i < points.size() - 1);
  }

  const CVector3f line = points.back().GetPointWR() - points[0].GetPointWR();
  const float length = line.Magnitude();
  const float rise = line.GetY();
  const CPFAreaManager& areas = search.Areas();
  if (above < 0.f) {
    // Without those that go up on the way down, and the other way around.
    if (points.size() > 2) {
      const float direction = rise >= 0.f ? 1.f : -1.f;
      for (CPathPoint* it = points.begin() + 1; it < points.end() - 1;) {
        const float change = it[0].GetPointWR().GetY() - it[-1].GetPointWR().GetY();
        if ((change >= 0.f ? 1.f : -1.f) != direction && __builtin_fabsf(change - rise) > 1.f) {
          it = points.erase(it, it + 1);
        } else {
          ++it;
        }
      }
    }
    if (points.size() > 2) {
      const CVector3f start = points[0].GetPointWR();
      for (int i = 1; i < points.size() - 1; ++i) {
        CPathPoint& point = points[i];
        CVector3f position = point.GetPointWR();
        const float areaY = areas.GetAreaById(point.GetArea())->GetTransform().Get(1, 3);
        const float distance = (position - start).Magnitude();
        if (const CPFRegion* const region = point.GetRegion()) {
          const float lineY = start.GetY() + rise * (distance / length);
          region->DropToGround(position);
          const float lowest = areaY + (height * 0.5f + position.GetY());
          position.SetY(CMath::Clamp(lowest, lineY, region->GetHeight() + lowest - height));
          point.SetPointWR(position);
        }
      }
    }
  }

  // No more than 5 meters from one to the next, as long as there is room.
  if (points.size() < points.capacity()) {
    int room = points.capacity() - points.size();
    for (int i = 0; i != points.size() - 1; ++i) {
      const CPathPoint& point = points[i];
      const CPathPoint& next = points[i + 1];
      if (point.GetArea() != next.GetArea() || point.GetType() != CPathPoint::kPT_Walk ||
          next.GetType() != CPathPoint::kPT_Walk) {
        continue;
      }
      CVector3f step = next.GetPointWR() - point.GetPointWR();
      const float parts = CMath::CeilingF(step.Magnitude() / 5.f);
      if (parts <= 1.f) {
        continue;
      }
      const int count = int(parts) <= room ? int(parts) - 1 : room;
      step = 1.f / (count + 1) * step;
      room -= count;
      CVector3f position = point.GetPointWR();
      CPFArea* const area = search.Areas().AreaById(point.GetArea());
      for (int j = 0; j < count; ++j) {
        position += step;
        const CPFRegion* const region = area->FindClosestRegionWR(
            position, search.GetFlags(), search.GetCreatureMask(), search.IsInAir(), 5.f, search.GetObstructions(),
            search.GetObstructionEntities(), CPFArea::ENearGroundCheckFilter(0), CPFArea::kDR_Unknown1);
        if (region != nullptr) {
          const CTransform4f& xf = area->GetTransform();
          const CVector3f areaPosition = xf.TransposeRotate(position - xf.GetColumn(3));
          ++i;
          points.insert(points.begin() + i, CPathPoint(&search.Areas(), point.GetArea(), areaPosition, -1,
                                                       region->GetIndex(), CPathPoint::kPT_Walk, -1, -1, 0.f));
        }
      }
      if (room <= 0) {
        break;
      }
    }
  }

  if (above >= 0.f) {
    CPathPoint& last = points.back();
    CVector3f position = last.GetPointWR();
    const CEntityGOC* const target = NActorTargeting::GetTargetEntityGoc(mgr, *GetEntityGOC(mgr));
    rstl::optional_object< float > actionHeight;
    if (target != nullptr) {
      const TUniqueId id =
          GetEntityGOC(mgr)->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureDeployActionBehavior));
      if (id != kInvalidUniqueId) {
        const CCreatureDeployActionBehaviorGOC* const action =
            static_cast< CCreatureDeployActionBehaviorGOC* >(mgr.ObjectManager().ComponentById(id));
        if (action != nullptr && action->IsDeployingAction()) {
          actionHeight = action->AdjustPositionHeightForAction(mgr, *target, position);
        }
      }
    }
    GetPathfindingComponent(mgr)->AdjustCreatureUp(mgr, position, target, actionHeight);
    last.SetPointWR(position);
  }

  if (points.size() < 3) {
    return;
  }
  const float weight = search.GetHeightChangeWeight();
  for (int i = 1; i < points.size() - 1; ++i) {
    CPathPoint& point = points[i];
    if (const CPFRegion* const region = GetRegionNear(points, i)) {
      CVector3f position = point.GetPoint();
      areas.GetAreaById(point.GetArea());
      region->DropToGround(position);
      const float lowest = height + position.GetY();
      const float highest = position.GetY() + region->GetHeight() - height;
      const float distance = (points[0].GetPoint() - point.GetPoint()).Magnitude();
      const float part = __builtin_fabsf(length) < 0.00001f ? 1.f : distance / length;
      point.Point().SetY(CMath::Clamp(lowest,
                                      (1.f - lineWeight) * (above + point.GetPoint().GetY()) +
                                          lineWeight * (points[0].GetPoint().GetY() + rise * part),
                                      highest));
    }
  }
  if (points.size() > 3) {
    for (int i = 1; i < points.size() - 1; ++i) {
      CPathPoint& point = points[i];
      if (const CPFRegion* const region = GetRegionNear(points, i)) {
        CVector3f position = point.GetPoint();
        const float areaY = areas.GetAreaById(point.GetArea())->GetTransform().Get(1, 3);
        region->DropToGround(position);
        const float lowest = height + position.GetY();
        const float highest = position.GetY() + region->GetHeight() - height;
        const float lastY = points[i - 1].GetPointWR().GetY();
        const float nextY = points[i + 1].GetPointWR().GetY();
        const float between = (1.f - weight) * lastY + weight * nextY;
        CVector3f result = point.GetPointWR();
        result.SetY(CMath::Clamp(areaY + lowest, between, areaY + highest));
        point.SetPointWR(result);
      }
    }
  }
}

inline void CCreatureNavigationLogic_Ground::UpdateSteeringMaxSpeed(CStateManager& mgr) {
  CSteeringGOC* const steering = GetSteeringComponent(mgr);
  const float speed = CCreatureNavigationLogic_Ground::GetMaxSpeed(mgr);
  steering->SetMaxSpeed(mgr, speed * GetOwner(mgr)->GetSeparationMaxSpeedMultiplier());
}

inline void CCreatureNavigationLogic_Ground::StartAnimationAtMoveSpeed(CStateManager& mgr) {
  CAnimationController& controller = GetAnimationControllerProxy(mgr)->GetController();
  controller.LocomotionState().SetSpeed(__builtin_fabsf(GetOwner(mgr)->GetMoveSpeed()));
}

void CCreatureNavigationLogic_Ground::ForwardLocomotion(CStateManager& mgr, EFSMStateMsg msg,
                                                        const CFSMProperties& properties, float dt) {
  switch (int(msg)) {
  case 0:
    StartAnimationAtMoveSpeed(mgr);
    GetPathfindingComponent(mgr)->SetLongestLookAhead(Data().mCommonNavigationData.xc_);
    mAllowCollisionAvoidance = true;
    break;
  case 1:
    UpdateSteeringMaxSpeed(mgr);
    break;
  case 2:
    mAllowCollisionAvoidance = false;
    break;
  }
  GetAnimationControllerProxy(mgr)->LocomotionAnimation(mgr, msg, properties, dt);
}

void CCreatureNavigationLogic_Ground::DirectionalLocomotion(CStateManager& mgr, EFSMStateMsg msg,
                                                            const CFSMProperties& properties, float dt) {
  switch (int(msg)) {
  case 0:
    GetPathfindingComponent(mgr)->SetLongestLookAhead(Data().mCommonNavigationData.x10_);
    mAllowCollisionAvoidance = true;
    EndSlowToStop();
    break;
  case 1:
    UpdateSteeringMaxSpeed(mgr);
    break;
  case 2:
    mAllowCollisionAvoidance = false;
    break;
  }
  GetAnimationControllerProxy(mgr)->LocomotionAnimation(mgr, msg, properties, dt);
}

void CCreatureNavigationLogic_Ground::LoopingForward(CStateManager& mgr, EFSMStateMsg msg,
                                                     const CFSMProperties& properties, float dt) {
  switch (int(msg)) {
  case 0:
    StartAnimationAtMoveSpeed(mgr);
    GetPathfindingComponent(mgr)->SetLongestLookAhead(Data().mCommonNavigationData.xc_);
    mAllowCollisionAvoidance = true;
    break;
  case 2:
    mAllowCollisionAvoidance = false;
    break;
  }
  GetAnimationControllerProxy(mgr)->LoopingAnimation(mgr, msg, properties, dt);
}

void CCreatureNavigationLogic_Ground::LoopingDirectional(CStateManager& mgr, EFSMStateMsg msg,
                                                         const CFSMProperties& properties, float dt) {
  switch (int(msg)) {
  case 0:
    GetPathfindingComponent(mgr)->SetLongestLookAhead(Data().mCommonNavigationData.x10_);
    mAllowCollisionAvoidance = true;
    break;
  case 1:
    UpdateSteeringMaxSpeed(mgr);
    break;
  case 2:
    mAllowCollisionAvoidance = false;
    break;
  }
  GetAnimationControllerProxy(mgr)->MasterSlaveGridParametersUpdate(mgr, msg, dt);
  GetAnimationControllerProxy(mgr)->LoopingAnimation(mgr, msg, properties, dt);
}

void CCreatureNavigationLogic_Ground::JumpToNextPathPoint(CStateManager& mgr, EFSMStateMsg msg,
                                                          const CFSMProperties& properties, float dt) {
  CAnimationControllerGOC* const animation = GetAnimationControllerComponent(mgr);
  const int state = animation->GetAnimationController().GetJumpState().GetState();
  // The animation moves it where it starts and lands, when the data says so.
  const bool movesByAnimation =
      Data().x4c_ && (state == CAnimCtrlState_Jump::kJS_Launch || state == CAnimCtrlState_Jump::kJS_Land);
  switch (int(msg)) {
  case 0:
    mJumping = true;
    animation->MovementHandler().SetFlags(movesByAnimation ? CAnimationMovementHandler::skMovementFlagsNone
                                                           : CAnimationMovementHandler::skMovementFlagsStopTranslation);
    Owner(mgr)->SetMovement(CVector3f::skZeroVector, 0.f);
    break;
  case 1:
    if (mJumpState != state) {
      animation->MovementHandler().SetFlags(movesByAnimation
                                                ? CAnimationMovementHandler::skMovementFlagsNone
                                                : CAnimationMovementHandler::skMovementFlagsStopTranslation);
    }
    break;
  case 2:
    mJumping = false;
    mJumpTarget.clear();
    animation->MovementHandler().SetFlags(CAnimationMovementHandler::skMovementFlagsNone);
    Owner(mgr)->RequestUpdatedPath(mgr);
    if (Data().x4c_) {
      Owner(mgr)->RestoreMoveSpeed();
    }
    break;
  }
  mJumpState = state;
  animation->GetProxy()->JumpAnimation(mgr, msg, properties, dt);
}

void CCreatureNavigationLogic_Ground::ClearObstruction(CStateManager& mgr, EFSMStateMsg msg,
                                                       const CFSMProperties& properties, float dt) {
  switch (int(msg)) {
  case 0:
    Owner(mgr)->SetMovement(CVector3f::skZeroVector, 0.f);
    break;
  case 2:
    mObstruction.clear();
    Owner(mgr)->RequestUpdatedPath(mgr);
    break;
  }
  GetAnimationControllerProxy(mgr)->OneShotAnimation(mgr, msg, properties, dt);
}

void CCreatureNavigationLogic_Ground::LedgeAssist(CStateManager& mgr, EFSMStateMsg msg,
                                                  const CFSMProperties& properties, float dt) {
  switch (int(msg)) {
  case 0:
    mSteppingUp = true;
    if (Data().x4e_) {
      GetPhysicsComponent(mgr)->SetMovementType(mgr, CDynamicActorCollisionGOC::kMT_Unknown1);
    } else {
      Owner(mgr)->SetMovementConstraintFlagsIfNeeded(
          mgr, CAnimationMovementHandler::skMovementFlagsStopTranslation.GetBits());
    }
    break;
  case 1:
    if (Data().x4e_) {
      GetPhysicsComponent(mgr)->SetMovementType(mgr, CDynamicActorCollisionGOC::kMT_Unknown1);
    }
    break;
  case 2:
    mSteppingUp = false;
    if (Data().x4e_) {
      GetPhysicsComponent(mgr)->SetMovementType(mgr, CDynamicActorCollisionGOC::kMT_Unknown0);
    } else {
      Owner(mgr)->SetMovementConstraintFlagsIfNeeded(mgr, CAnimationMovementHandler::skMovementFlagsNone.GetBits());
    }
    break;
  }
  GetAnimationControllerProxy(mgr)->PASMasterSlaveOneShotAnimation(mgr, msg, properties, dt);
}

void CCreatureNavigationLogic_Ground::SlowToStop(CStateManager& mgr, EFSMStateMsg msg,
                                                 const CFSMProperties& properties, float dt) {
  switch (int(msg)) {
  case 0:
    StartAnimationAtMoveSpeed(mgr);
    break;
  case 1: {
    CCreatureNavigateBehaviorGOC* const owner = Owner(mgr);
    const float speed = owner->GetMoveSpeed();
    if (!close_enough(speed, 0.f)) {
      if (CPhysicsObject* const object = GetPhysicsComponent(mgr)->PhysicsObject(mgr)) {
        if (speed < 0.1f) {
          object->Stop();
          owner->SetMovement(CVector3f::skZeroVector, 0.f);
        } else {
          const float slower = CMath::FastMax(0.f, speed + speed * -10.f * dt);
          owner->SetMoveSpeed(slower);
          const CVector3f direction = owner->GetMoveDirection();
          owner->SetMoveDirection(direction.AsNormalizedOrZero() * slower);
        }
      }
    }
    GetAnimationControllerProxy(mgr)->GetController().SetSteering(owner->GetMoveDirection());
    break;
  }
  }
  GetAnimationControllerProxy(mgr)->LocomotionAnimation(mgr, msg, properties, dt);
}
