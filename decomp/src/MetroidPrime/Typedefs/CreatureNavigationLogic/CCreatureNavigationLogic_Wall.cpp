#include "MetroidPrime/Typedefs/CreatureNavigationLogic/CCreatureNavigationLogic_Wall.hpp"

#include "Kyoto/Animation/CAnimNotify.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Math/FastSqrt.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CAnimationController.hpp"
#include "MetroidPrime/CAnimationControllerProxy.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArchitectureSupport.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CTerrainAlignment.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureMovementGOC.hpp"
#include "MetroidPrime/Components/CCreatureNavigateBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreaturePatrolBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureTurnBehaviorGOC.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/CPathFindGOC.hpp"
#include "MetroidPrime/Components/CSteeringGOC.hpp"
#include "MetroidPrime/Components/CTerrainAlignmentGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NActorMovement.hpp"
#include "MetroidPrime/PathFinding/CPathFindPointSearch.hpp"
#include <float.h>

CCreatureNavigationLogic_Wall::CCreatureNavigationLogic_Wall(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureNavigationLogic(properties)
, mOwnerId(kInvalidUniqueId)
, mTerrainAlignmentId(kInvalidUniqueId)
, mPatrolBehaviorId(kInvalidUniqueId)
, mPreferredVelocity(0.f, 0.f, 0.f)
, x30_(0.f)
, mFaceDirection(0.f, 0.f, 0.f)
, mNavigateSurface(Data().x54_)
, mSurfaceTime(0.f)
, mAttachment(kA_None)
, mSurfaceOffset(Data().x44_ + 0.01f)
, mAttachCosine(CMath::FastCosR(Data().x4c_ * 0.017453292f))
, x68_(CMath::FastCosR(Data().x50_ * 0.017453292f))
, x6c_(false)
, mLostSurface(false)
, mWayPoint(0)
, mUsePointSearch(false) {}

CCreatureNavigationLogic_Wall::~CCreatureNavigationLogic_Wall() {}

TYPEDEF_CLASS_SOURCE(CreatureNavigationLogic_Wall, 0x2f34c084)
TYPEDEF_CLASS_BUILDS(CreatureNavigationLogic_Wall, CreatureNavigationLogic)

bool CCreatureNavigationLogic_Wall::EntityLoaded(CStateManager& mgr, TUniqueId owner) {
  mOwnerId = owner;
  if (!CacheRequiredComponents(mgr)) {
    return false;
  }
  AddAnimationUserEventHandlers(mgr);
  return true;
}

bool CCreatureNavigationLogic_Wall::CacheRequiredComponents(const CStateManager& mgr) {
  const CEntityGOC* const entity = GetEntityGOC(mgr);
  mTerrainAlignmentId = entity->GetFirstComponentByComponentType(EGOComponentType(0x2d0f036c));
  const bool found = mTerrainAlignmentId != kInvalidUniqueId;
  mPatrolBehaviorId = entity->GetFirstComponentByComponentType(EGOComponentType(0xfc76d74c));
  return found;
}

void CCreatureNavigationLogic_Wall::AddAnimationUserEventHandlers(CStateManager& mgr) {
  CAnimationControllerGOC* const animation = GetAnimationControllerComponent(mgr);
  animation->UserEventRouter().AddHandler(20016, {this, &CCreatureNavigationLogic_Wall::HandleSurfaceAttachment});
  animation->UserEventRouter().AddHandler(20017, {this, &CCreatureNavigationLogic_Wall::HandleSurfaceAttachment});
}

void CCreatureNavigationLogic_Wall::HandleSurfaceAttachment(CStateManager& mgr, const CAnimUserNotify& notify) {
  mNavigateSurface = notify.GetType() == 20016;
}

const CCreatureNavigateBehaviorGOC* CCreatureNavigationLogic_Wall::GetOwner(const CStateManager& mgr) const {
  return CCreatureNavigateBehaviorGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mOwnerId));
}

CCreatureNavigateBehaviorGOC* CCreatureNavigationLogic_Wall::Owner(const CStateManager& mgr) const {
  return const_cast< CCreatureNavigateBehaviorGOC* >(
      CCreatureNavigateBehaviorGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mOwnerId)));
}

const CEntityGOC* CCreatureNavigationLogic_Wall::GetEntityGOC(const CStateManager& mgr) const {
  return GetOwner(mgr)->EntityGOC();
}

CEntityGOC* CCreatureNavigationLogic_Wall::EntityGOC(CStateManager& mgr) {
  return GetOwner(mgr)->EntityGOC();
}

const SLdrCommonNavigationData& CCreatureNavigationLogic_Wall::GetCommonData() const {
  return Data().mCommonNavigationData;
}

CAnimationControllerGOC*
CCreatureNavigationLogic_Wall::GetAnimationControllerComponent(const CStateManager& mgr) const {
  return GetOwner(mgr)->GetAnimationControllerComponent(mgr);
}

CAnimationControllerProxy* CCreatureNavigationLogic_Wall::GetAnimationControllerProxy(const CStateManager& mgr) const {
  return GetOwner(mgr)->GetAnimationControllerProxy(mgr);
}

CDynamicActorCollisionGOC* CCreatureNavigationLogic_Wall::GetPhysicsComponent(const CStateManager& mgr) const {
  return GetOwner(mgr)->GetPhysicsComponent(mgr);
}

CSteeringGOC* CCreatureNavigationLogic_Wall::GetSteeringComponent(const CStateManager& mgr) const {
  return GetOwner(mgr)->GetSteeringComponent(mgr);
}

CCreatureTurnBehaviorGOC* CCreatureNavigationLogic_Wall::GetTurnBehavior(const CStateManager& mgr) const {
  return GetOwner(mgr)->GetTurnBehavior(mgr);
}

CPathFindGOC* CCreatureNavigationLogic_Wall::GetPathFindGOC(const CStateManager& mgr) const {
  return GetOwner(mgr)->GetPathfindingComponent(mgr);
}

CCreatureMovementGOC* CCreatureNavigationLogic_Wall::GetMovementComponent(const CStateManager& mgr) const {
  return GetOwner(mgr)->GetMovementComponent(mgr);
}

const CCreaturePatrolBehaviorGOC* CCreatureNavigationLogic_Wall::GetPatrolBehavior(const CStateManager& mgr) const {
  return CCreaturePatrolBehaviorGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPatrolBehaviorId));
}

CTerrainAlignmentGOC* CCreatureNavigationLogic_Wall::GetTerrainAlignmentGOC(const CStateManager& mgr) const {
  return const_cast< CTerrainAlignmentGOC* >(
      CTerrainAlignmentGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTerrainAlignmentId)));
}

void CCreatureNavigationLogic_Wall::Deactivate(CStateManager& mgr) {
  mPreferredVelocity = CVector3f(0.f, 0.f, 0.f);
  x30_ = 0.f;
  mFaceDirection = CVector3f(0.f, 0.f, 0.f);
}

void CCreatureNavigationLogic_Wall::ConnectFunctors(CStateManager& mgr) {
  if (CCreatureTurnBehaviorGOC* const turn = GetTurnBehavior(mgr)) {
    turn->PushGetDesiredFaceDirOverrideFunctor({this, &CCreatureNavigationLogic_Wall::GetDesiredFaceDir});
    turn->PushGetTurnThresholdOverrideFunctor({this, &CCreatureNavigationLogic_Wall::GetTurnThreshold});
  }
}

void CCreatureNavigationLogic_Wall::DisconnectFunctors(CStateManager& mgr) {
  if (CCreatureTurnBehaviorGOC* const turn = GetTurnBehavior(mgr)) {
    turn->PopGetDesiredFaceDirOverrideFunctor({this, &CCreatureNavigationLogic_Wall::GetDesiredFaceDir});
    turn->PopGetTurnThresholdOverrideFunctor({this, &CCreatureNavigationLogic_Wall::GetTurnThreshold});
  }
}

const rstl::optional_object< CVector3f > CCreatureNavigationLogic_Wall::GetDesiredFaceDir(const CStateManager& mgr, float dt) const {
  if (close_enough(mFaceDirection, CVector3f::skZeroVector, 0.0001f)) {
    return rstl::optional_object< CVector3f >();
  }
  return mFaceDirection;
}

const CRelAngle CCreatureNavigationLogic_Wall::GetTurnThreshold(const CStateManager& mgr) const {
  return CRelAngle::FromDegrees(Data().x40_);
}

void CCreatureNavigationLogic_Wall::ConnectFSM(CFiniteStateMachineInstance& fsm) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("NavigateSurface_IsAttachedToSurface"), {this, &CCreatureNavigationLogic_Wall::IsAttachedToSurface}},
      {FSM_NAME("NavigateSurface_CanAttachToSurface"), {this, &CCreatureNavigationLogic_Wall::CanAttachToSurface}},
      {FSM_NAME("NavigateSurface_CanDetachFromSurface"), {this, &CCreatureNavigationLogic_Wall::CanDetachFromSurface}},
      {FSM_NAME("NavigateSurface_ShouldNavigateSurface"), {this, &CCreatureNavigationLogic_Wall::ShouldNavigateSurface}},
  };
  fsm.ConnectTriggers(triggers, 4);
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("NavigateSurface_AttachToSurface"), {this, &CCreatureNavigationLogic_Wall::AttachToSurface}},
      {FSM_NAME("NavigateSurface_DetachFromSurface"), {this, &CCreatureNavigationLogic_Wall::DetachFromSurface}},
      {FSM_NAME("NavigateSurface_UpdateSurfaceAlignment"), {this, &CCreatureNavigationLogic_Wall::UpdateSurfaceAlignment}},
      {FSM_NAME("NavigateSurface_StartNavigatingSurface"), {this, &CCreatureNavigationLogic_Wall::StartNavigatingSurface}},
      {FSM_NAME("NavigateSurface_StopNavigatingSurface"), {this, &CCreatureNavigationLogic_Wall::StopNavigatingSurface}},
  };
  fsm.ConnectFunctions(functions, 5);
}

bool CCreatureNavigationLogic_Wall::IsAttachedToSurface(CStateManager& mgr, const CFSMProperties& properties) const {
  return IsAttachedToSurface(mgr);
}

bool CCreatureNavigationLogic_Wall::IsAttachedToSurface(const CStateManager& mgr) const {
  return mAttachment == kA_Attached && (HasSurface(mgr) || mLostSurface);
}

bool CCreatureNavigationLogic_Wall::CanAttachToSurface(CStateManager& mgr, const CFSMProperties& properties) const {
  return mAttachment != kA_Attached && HasSurface(mgr);
}

bool CCreatureNavigationLogic_Wall::CanDetachFromSurface(CStateManager& mgr, const CFSMProperties& properties) const {
  return mAttachment == kA_Attaching || mAttachment == kA_Attached;
}

bool CCreatureNavigationLogic_Wall::ShouldNavigateSurface(CStateManager& mgr, const CFSMProperties& properties) const {
  return mNavigateSurface;
}

void CCreatureNavigationLogic_Wall::StartNavigatingSurface(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  mNavigateSurface = true;
}

void CCreatureNavigationLogic_Wall::StopNavigatingSurface(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  mNavigateSurface = false;
}

rstl::optional_object< CPlane > CCreatureNavigationLogic_Wall::GetSurface(const CStateManager& mgr) const {
  if (mAttachment == kA_None || mAttachment == kA_Attaching) {
    const CTerrainAlignment* const alignment = GetTerrainAlignmentGOC(mgr)->GetAlignment();
    return alignment != nullptr ? alignment->GetPlane() : rstl::optional_object< CPlane >();
  }
  if (mAttachment != kA_Attached) {
    return rstl::optional_object< CPlane >();
  }
  const CTerrainAlignment* const alignment = GetTerrainAlignmentGOC(mgr)->GetAlignment();
  if (alignment != nullptr && alignment->GetPlane().valid()) {
    return alignment->GetPlane();
  }
  return mSurface;
}

bool CCreatureNavigationLogic_Wall::HasSurface(const CStateManager& mgr) const {
  return GetSurface(mgr).valid();
}

CVector3f CCreatureNavigationLogic_Wall::GetSurfacePoint(const CStateManager& mgr) const {
  const CTransform4f& xf = GetEntityGOC(mgr)->Placement().mTransform;
  return xf.GetColumn(3) - xf.GetColumn(1) * mSurfaceOffset;
}

bool CCreatureNavigationLogic_Wall::IsPointNearPlane(const CVector3f& point, const CPlane& plane) const {
  return __builtin_fabsf(plane.GetHeight(point)) <= 0.5f;
}

float CCreatureNavigationLogic_Wall::GetDistanceToTargetPositionSquared(const CStateManager& mgr) const {
  const rstl::optional_object< CVector3f >& target = GetOwner(mgr)->GetTargetPosition();
  return target.valid() ? (*target - GetSurfacePoint(mgr)).MagSquared() : FLT_MAX;
}

bool CCreatureNavigationLogic_Wall::IsOrientedToSurface(const CStateManager& mgr) const {
  const rstl::optional_object< CPlane > surface = GetSurface(mgr);
  if (surface.valid()) {
    return CVector3f::Dot(GetEntityGOC(mgr)->Placement().mTransform.GetColumn(1), surface->GetNormal()) > mAttachCosine;
  }
  return false;
}

void CCreatureNavigationLogic_Wall::SnapToPlane(CStateManager& mgr, const CPlane& plane, const CVector3f& point,
                                                float weight) {
  if (CPhysicsObject* const object = GetPhysicsComponent(mgr)->PhysicsObject(mgr)) {
    const CVector3f target = point * (1.f - weight) + plane.GetClosestPoint(point) * weight;
    object->TeleportObject(target + object->GetTransform().GetColumn(1) * mSurfaceOffset, object->GetState().GetRotation(),
                           CPhysicsObject::ERetainPrevious(1));
  }
}

void CCreatureNavigationLogic_Wall::AreaEntitiesLoaded(CStateManager& mgr) {
  mUsePointSearch = GetPathFindGOC(mgr)->GetPointSearch() != nullptr;
  UpdateTerrainAlignment(mgr)->Set88(!mNavigateSurface);
}

inline CTerrainAlignmentGOC* CCreatureNavigationLogic_Wall::UpdateTerrainAlignment(CStateManager& mgr) {
  CTerrainAlignmentGOC* const component = GetTerrainAlignmentGOC(mgr);
  component->SetIsTerrainAlignmentActive(true);
  if (CTerrainAlignment* const alignment = component->Alignment()) {
    alignment->Set10F(!mNavigateSurface);
  }
  return component;
}

void CCreatureNavigationLogic_Wall::Activate(CStateManager& mgr) {
  CCreatureNavigateBehaviorGOC* const owner = Owner(mgr);
  if (const CPhysicsObject* const object = GetPhysicsComponent(mgr)->GetPhysicsObject(mgr)) {
    const CVector3f moved = object->GetState().GetTranslation() - object->GetState().GetPreviousTranslation();
    const CVector3f velocity = moved * ReciprocalEstimateF(CGameArchitectureSupport::GetSimulationTimeStep());
    owner->SetMovement(velocity, velocity.Magnitude());
  }
}

void CCreatureNavigationLogic_Wall::Reset(CStateManager& mgr) {
  mPreferredVelocity = CVector3f(0.f, 0.f, 0.f);
  x30_ = 0.f;
  mFaceDirection = CVector3f(0.f, 0.f, 0.f);
  mSurface.clear();
  mSurfaceTime = 0.f;
  mAttachment = kA_None;
  x6c_ = false;
  mLostSurface = false;
  mWayPoint = 0;
  UpdateTerrainAlignment(mgr);
  mNavigateSurface = Data().x54_;
}

void CCreatureNavigationLogic_Wall::AttachToSurface(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  if (mAttachment == kA_Attached) {
    return;
  }
  if (mAttachment != kA_Attaching) {
    CCreatureMovementGOC* const movement = GetMovementComponent(mgr);
    movement->SetGravityEnabled(mgr, false);
    if (CPhysicsObject* const object = GetPhysicsComponent(mgr)->PhysicsObject(mgr)) {
      object->State().SetVelocity(CVector3f::skZeroVector);
    }
    movement->SetMovementContext(mgr, NActorMovement::kC_Unknown5);
    mAttachment = kA_Attaching;
  }
  UpdateSurfaceAlignment(mgr, dt, FLT_MAX, 1.f);
  if (HasSurface(mgr) && IsOrientedToSurface(mgr)) {
    mAttachment = kA_Attached;
  }
}

void CCreatureNavigationLogic_Wall::DetachFromSurface(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  if (mAttachment == kA_None) {
    return;
  }
  CTransform4f xf = GetEntityGOC(mgr)->Placement().mTransform;
  CDynamicActorCollisionGOC* const physics = GetPhysicsComponent(mgr);
  CCreatureMovementGOC* const movement = GetMovementComponent(mgr);
  if (CPhysicsObject* const object = physics->PhysicsObject(mgr)) {
    object->State().ClearForcesAndImpulses();
  }
  movement->SetGravityEnabled(mgr, true);
  movement->SetMovementContext(mgr, NActorMovement::kC_Unknown1);
  physics->SetMovementType(mgr, CDynamicActorCollisionGOC::kMT_Unknown1);
  const rstl::optional_object< CPlane > surface = GetSurface(mgr);
  if (surface.valid()) {
    xf.AddTranslation(surface->GetNormal() * 0.01f);
  }
  if (CVector3f::Dot(xf.GetColumn(1), CVector3f(0.f, 1.f, 0.f)) < -0.999f) {
    static const CRelAngle skTilt = CRelAngle::FromDegrees(6.f); // from a ceiling; the name is a guess
    xf.RotateLocalX(skTilt);
  }
  movement->Teleport(mgr, xf, CPhysicsObject::ERetainPrevious(1));
  x6c_ = false;
  mLostSurface = false;
  mAttachment = kA_None;
}

void CCreatureNavigationLogic_Wall::UpdateSurfaceAlignment(CStateManager& mgr, const CFSMProperties& properties,
                                                           float dt) {
  const CTerrainAlignmentGOC* const component = GetTerrainAlignmentGOC(mgr);
  const float turnSpeed = component->GetAlignment() != nullptr ? component->GetAlignment()->GetE4() : 240.f;
  switch (mAttachment) {
  case kA_None:
    UpdateSurfaceAlignment(mgr, dt, turnSpeed, Data().x48_);
    break;
  case kA_Attaching:
    UpdateSurfaceAlignment(mgr, dt, FLT_MAX, 1.f);
    break;
  case kA_Attached:
    UpdateSurfaceAlignment(mgr, dt, turnSpeed, Data().x48_);
    if (component->GetAlignment() != nullptr && component->GetAlignment()->GetPlane().valid()) {
      mSurface = *component->GetAlignment()->GetPlane();
      mSurfaceTime = 0.1f;
    } else if (mSurfaceTime > 0.f) {
      mSurfaceTime -= dt;
      if (mSurfaceTime <= 0.f) {
        mSurface.clear();
      }
    }
    break;
  }
}

float CCreatureNavigationLogic_Wall::GetMaxSpeed(const CStateManager& mgr) const {
  const CCreatureNavigateBehaviorGOC* const owner = GetOwner(mgr);
  const SLdrCommonNavigationData& data = Data().mCommonNavigationData;
  if (data.x30_) {
    if (owner->GetMaxSpeedOverride().valid() && *owner->GetMaxSpeedOverride() != -1.f) {
      return *owner->GetMaxSpeedOverride();
    }
    const rstl::optional_object< NCreaturePasDefs::ELocomotionAnimation >& wanted =
        owner->GetMaxSpeedAnimationOverride();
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
  }
  if (Data().mCommonNavigationData.x30_) {
    return GetAnimationControllerComponent(mgr)->GetAnimationController().GetLocomotionState().GetMaxNonScaledSpeed();
  }
  return Data().mCommonNavigationData.x4_;
}

NCommonFunctors::EUpdateResult CCreatureNavigationLogic_Wall::ProcessSteeringHandler(CStateManager& mgr, float dt) {
  CCreatureNavigateBehaviorGOC* const owner = Owner(mgr);
  if (owner->Getx2f4() || owner->Getx2f5()) {
    owner->KeepMoveSpeed();
    UpdateLocomotionVars(mgr, dt, mPreferredVelocity, x30_);
    owner->SetMoveFacing(x30_ > 0.f ? mPreferredVelocity.AsNormalized() : CVector3f::skZeroVector);
    owner->SetMovement(mPreferredVelocity, x30_);
    if (!owner->HasCustomSteeringUpdate()) {
      CSteeringGOC* const steering = GetSteeringComponent(mgr);
      const CVector3f direction = owner->GetMoveDirection();
      const CVector3f facing = owner->GetMoveFacing();
      steering->AddSteeringCommand(direction, facing, 1.f);
    }
  }
  return NCommonFunctors::kUR_Done;
}

void CCreatureNavigationLogic_Wall::UpdateLocomotionVars(CStateManager& mgr, float dt, CVector3f& direction,
                                                         float& speed) const {
  if (close_enough(mFaceDirection, CVector3f::skZeroVector, 0.0001f) ||
      !GetSteeringComponent(mgr)->IsSteeringEnabled()) {
    direction = CVector3f::skZeroVector;
    speed = 0.f;
    return;
  }
  const CCreatureNavigateBehaviorGOC* const owner = GetOwner(mgr);
  speed += Data().mCommonNavigationData.x14_ * dt;
  speed = CMath::FastMin(speed, GetMaxSpeed(mgr));
  direction = GetEntityGOC(mgr)->Placement().mTransform.GetColumn(2) * speed;

  // Not further than to where it stops.
  const rstl::optional_object< CVector3f > target = owner->GetTargetPosition();
  if (!target.valid()) {
    return;
  }
  const rstl::optional_object< CPlane > surface = GetSurface(mgr);
  if (surface.valid() && IsPointNearPlane(*target, *surface)) {
    const CVector3f point = GetSurfacePoint(mgr);
    const float distanceSquared = (surface->GetClosestPoint(*target) - point).MagSquared();
    if (distanceSquared < speed * dt * (speed * dt)) {
      speed = FastSqrtF(distanceSquared) / dt;
      speed = CMath::FastMax(
          speed,
          GetAnimationControllerProxy(mgr)->GetController().GetLocomotionState().GetTimeScaledInfo().mMinSpeed);
      direction = direction.AsNormalizedOrZero() * speed;
    }
  }
}

void CCreatureNavigationLogic_Wall::OnSteeringFinished(CStateManager& mgr, const CVector3f& direction, float dt) {}

CVector3f CCreatureNavigationLogic_Wall::GetDesiredMoveDirection(const CStateManager& mgr) const {
  CVector3f target;
  if (const CPathFindPointSearch* const search = GetPathFindGOC(mgr)->GetPointSearch()) {
    if (mWayPoint >= search->GetWayPoints().size()) {
      return CVector3f::skZeroVector;
    }
    target = search->GetWayPoints()[mWayPoint];
  } else {
    const CCreatureNavigateBehaviorGOC* const owner = GetOwner(mgr);
    if (!owner->GetTargetPosition().valid()) {
      return CVector3f::skZeroVector;
    }
    target = *owner->GetTargetPosition();
  }

  const CVector3f offset = target - GetSurfacePoint(mgr);
  if (close_enough(offset, CVector3f::skZeroVector, 0.0001f)) {
    return CVector3f::skZeroVector;
  }
  const rstl::optional_object< CPlane > surface = GetSurface(mgr);
  if (!surface.valid()) {
    return CVector3f::skZeroVector;
  }
  const CTransform4f& xf = GetEntityGOC(mgr)->Placement().mTransform;
  const CVector3f along = surface->ProjectVectorOntoPlane(offset);
  if (!IsPointNearPlane(target, *surface)) {
    // It goes on when the target, on another surface, is close behind it.
    const CVector3f forward = xf.GetColumn(2);
    if (CVector3f::Dot(along, forward) < 0.f && along.MagSquared() < 0.25f) {
      return surface->ProjectVectorOntoPlane(forward).AsNormalizedOrZero();
    }
  }
  return along.AsNormalizedOrZero();
}

void CCreatureNavigationLogic_Wall::RotateToDirection(CStateManager& mgr, CVector3f from, CVector3f to, float speed,
                                                      float dt) {
  CPhysicsObject* const object = GetPhysicsComponent(mgr)->PhysicsObject(mgr);
  if (object == nullptr) {
    return;
  }
  const CQuaternion turn = CQuaternion::SafeShortestRotationArcClamped(from, to, CRelAngle::FromDegrees(speed * dt));
  const CQuaternion localTurn(turn.GetScalar(), object->GetTransform().TransposeRotate(turn.GetVector()));
  const CQuaternion rotation = CQuaternion::Multiply(object->GetState().GetRotation(), localTurn).BuildNormalized();
  CEntityGOC* const entity = EntityGOC(mgr);
  entity->SetTransform(rotation.BuildTransform4f(entity->Placement().mTranslation));
  object->TeleportObject(object->GetState().GetTranslation(), rotation, CPhysicsObject::ERetainPrevious(1));
}

void CCreatureNavigationLogic_Wall::SnapToSurface(CStateManager& mgr, const CTerrainAlignment& alignment,
                                                  const CVector3f& point, float weight) {
  if (CPhysicsObject* const object = GetPhysicsComponent(mgr)->PhysicsObject(mgr)) {
    const CVector3f closest = alignment.CalculateClosestPointOnClosestSurface(point);
    object->TeleportObject(closest + object->GetTransform().GetColumn(1) * mSurfaceOffset,
                           object->GetState().GetRotation(), CPhysicsObject::ERetainPrevious(1));
  }
}

void CCreatureNavigationLogic_Wall::SnapToSurfaceAlignment(CStateManager& mgr, float dt) {
  UpdateSurfaceAlignment(mgr, dt, FLT_MAX, 1.f);
}

void CCreatureNavigationLogic_Wall::UpdateSurfaceAlignment(CStateManager& mgr, float dt, float turnSpeed,
                                                           float weight) {
  CTerrainAlignment* const alignment = GetTerrainAlignmentGOC(mgr)->Alignment();
  if (alignment == nullptr) {
    return;
  }
  const CVector3f point = GetSurfacePoint(mgr);
  const rstl::optional_object< CVector3f > facePosition = GetOwner(mgr)->GetFacePosition();
  const float lastTurnSpeed = alignment->GetE4();
  alignment->SetE4(turnSpeed);
  alignment->Update(mgr, *GetPhysicsComponent(mgr), point, dt, facePosition);
  alignment->SetE4(lastTurnSpeed);

  switch (mAttachment) {
  case kA_Attached: {
    const rstl::optional_object< CPlane > surface = GetSurface(mgr);
    if (surface.valid()) {
      mLostSurface = false;
      x6c_ = CVector3f::Dot(surface->GetNormal(), CVector3f(0.f, 1.f, 0.f)) > x68_;
      SnapToPlane(mgr, *surface, point, weight);
      UpdateCharacterTypes(mgr, alignment->GetMaterial());
    } else {
      x6c_ = false;
      mLostSurface = true;
      const CVector3f direction = GetMovementComponent(mgr)->GetMovementDirectionVectorWR(mgr);
      if (!close_enough(direction, CVector3f::skZeroVector, 0.0001f)) {
        RotateToDirection(mgr, GetEntityGOC(mgr)->Placement().mTransform.GetColumn(1), direction, turnSpeed, dt);
      }
    }
    break;
  }
  case kA_Attaching: {
    const rstl::optional_object< CPlane > surface = GetSurface(mgr);
    if (surface.valid()) {
      SnapToPlane(mgr, *surface, GetSurfacePoint(mgr), weight);
    }
    break;
  }
  default:
    break;
  }
}

void CCreatureNavigationLogic_Wall::UpdateCharacterTypes(CStateManager& mgr, const CCollisionMaterial& material) {
  const int materialType = material.GetMaterialType();
  const int worldType = material.GetWorldType();
  if (materialType != -1) {
    GetAnimationControllerProxy(mgr)->GetController().GetChar().SetCurrentMaterial(materialType);
  }
  if (worldType != -1) {
    GetAnimationControllerProxy(mgr)->GetController().GetChar().SetCurrentWorld(worldType);
  }
}

void CCreatureNavigationLogic_Wall::ForwardLocomotion(CStateManager& mgr, EFSMStateMsg msg,
                                                      const CFSMProperties& properties, float dt) {
  switch (int(msg)) {
  case 1: {
    CSteeringGOC* const steering = GetSteeringComponent(mgr);
    steering->SetMaxSpeed(mgr, GetMaxSpeed(mgr));
    UpdatePointPathInfo(mgr);
    mFaceDirection = GetDesiredMoveDirection(mgr);
    if (!close_enough(mFaceDirection, CVector3f::skZeroVector, 0.0001f)) {
      RotateToDirection(mgr, GetEntityGOC(mgr)->Placement().mTransform.GetColumn(2), mFaceDirection, Data().x3c_, dt);
    }
    break;
  }
  case 2:
    GetSteeringComponent(mgr)->ClearMaxSpeed(mgr);
    break;
  }
  GetAnimationControllerProxy(mgr)->LocomotionAnimation(mgr, msg, properties, dt);
}

void CCreatureNavigationLogic_Wall::UpdatePointPathInfo(CStateManager& mgr) {
  CPathFindPointSearch* const search = GetPathFindGOC(mgr)->GetPointSearch();
  if (search == nullptr) {
    return;
  }
  if (mWayPoint < search->GetWayPoints().size()) {
    if (close_enough(GetSurfacePoint(mgr), search->GetWayPoints()[mWayPoint], GetOwner(mgr)->GetDesiredDistance())) {
      ++mWayPoint;
    }
  } else {
    search->ClearWayPoints();
  }
}

void CCreatureNavigationLogic_Wall::Think(CStateManager& mgr, float dt) {}

bool CCreatureNavigationLogic_Wall::ShouldUsePathFind() const {
  return false;
}

bool CCreatureNavigationLogic_Wall::ShouldUsePointSearch() const {
  return mUsePointSearch;
}

bool CCreatureNavigationLogic_Wall::ShouldWait(const CStateManager& mgr) const {
  return false;
}

bool CCreatureNavigationLogic_Wall::AllowCollisionAvoidance(const CStateManager& mgr) const {
  return false;
}

CVector3f
CCreatureNavigationLogic_Wall::GetPreferredVelocity(const CStateManager& mgr) const {
  return mPreferredVelocity;
}

void CCreatureNavigationLogic_Wall::IssueJumpRequest(CStateManager& mgr, const CVector3f& target) {}

bool CCreatureNavigationLogic_Wall::ShouldJump(const CStateManager& mgr) const {
  return false;
}

bool CCreatureNavigationLogic_Wall::IsJumping() const {
  return false;
}

void CCreatureNavigationLogic_Wall::IssueClearObstructionRequest(CStateManager& mgr, const CPathPoint& point) {}

bool CCreatureNavigationLogic_Wall::ShouldClearObstruction(const CStateManager& mgr) const {
  return false;
}

bool CCreatureNavigationLogic_Wall::ShouldChangeMovementContext(const CStateManager& mgr) const {
  return false;
}

void CCreatureNavigationLogic_Wall::CheckForLedgeAssist(const CStateManager& mgr, float dt) {}

bool CCreatureNavigationLogic_Wall::ShouldLedgeAssist() const {
  return false;
}

void CCreatureNavigationLogic_Wall::ResetLedgeAssist() {}

bool CCreatureNavigationLogic_Wall::IsSteppingUp() const {
  return false;
}

int CCreatureNavigationLogic_Wall::GetLedgeAssistStepUpHeight() const {
  return -1;
}

bool CCreatureNavigationLogic_Wall::AllowActiveTurns() const {
  return false;
}

bool CCreatureNavigationLogic_Wall::AllowSkidTurns() const {
  return false;
}

void CCreatureNavigationLogic_Wall::ActiveTurn(CStateManager& mgr, EFSMStateMsg msg,
                                               const CFSMProperties& properties, float dt) {}

void CCreatureNavigationLogic_Wall::SkidTurn(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties,
                                             float dt) {}

void CCreatureNavigationLogic_Wall::ForwardLocomotionApproach(CStateManager& mgr, EFSMStateMsg msg,
                                                              const CFSMProperties& properties, float dt) {}

void CCreatureNavigationLogic_Wall::SlowToStop(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties,
                                               float dt) {
  ForwardLocomotion(mgr, msg, properties, dt);
}

void CCreatureNavigationLogic_Wall::AdjustPath(CStateManager& mgr) {
  mWayPoint = 0;
}

void CCreatureNavigationLogic_Wall::DirectionalLocomotion(CStateManager& mgr, EFSMStateMsg msg,
                                                          const CFSMProperties& properties, float dt) {
  ForwardLocomotion(mgr, msg, properties, dt);
}

void CCreatureNavigationLogic_Wall::LoopingForward(CStateManager& mgr, EFSMStateMsg msg,
                                                   const CFSMProperties& properties, float dt) {
  ForwardLocomotion(mgr, msg, properties, dt);
}

void CCreatureNavigationLogic_Wall::LoopingDirectional(CStateManager& mgr, EFSMStateMsg msg,
                                                       const CFSMProperties& properties, float dt) {
  ForwardLocomotion(mgr, msg, properties, dt);
}

void CCreatureNavigationLogic_Wall::JumpToNextPathPoint(CStateManager& mgr, EFSMStateMsg msg,
                                                        const CFSMProperties& properties, float dt) {
  ForwardLocomotion(mgr, msg, properties, dt);
}

void CCreatureNavigationLogic_Wall::ClearObstruction(CStateManager& mgr, EFSMStateMsg msg,
                                                     const CFSMProperties& properties, float dt) {
  ForwardLocomotion(mgr, msg, properties, dt);
}

void CCreatureNavigationLogic_Wall::LedgeAssist(CStateManager& mgr, EFSMStateMsg msg,
                                                const CFSMProperties& properties, float dt) {
  ForwardLocomotion(mgr, msg, properties, dt);
}
