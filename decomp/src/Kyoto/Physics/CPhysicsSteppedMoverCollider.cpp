#include "Kyoto/Physics/CPhysicsSteppedMoverCollider.hpp"

#include "Collision/CCollidableCapsule.hpp"
#include "Collision/CCollidableSphere.hpp"
#include "Collision/CCollisionInfoList.hpp"
#include "Collision/CEdge.hpp"
#include "Collision/NCollisionUtils.hpp"
#include "Kyoto/CFourCC.hpp"
#include "Kyoto/Math/CCapsule.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Physics/CPhysicsCollisionFailsafe.hpp"
#include "Kyoto/Physics/CPhysicsMotionState.hpp"
#include "Kyoto/Physics/CPhysicsSimulationObject.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/Physics/IPhysicsCollisionResultFilter.hpp"
#include "Kyoto/Physics/IPhysicsMovementIntegrator.hpp"
#include "Kyoto/Physics/NPhysicsSimulationUtils.hpp"
#include "Kyoto/Physics/NPhysicsUtils.hpp"

#include <float.h>

static const CFourCC kType('S', 'T', 'E', 'P');

// The names of all these are guesses.
static const float kNothingLeft = 0.00001f; // of the time
static const int kMaxRounds = 10;
static const int kRoundsBeforeGivingUp = 5;
static const float kSameVelocity = 0.0001f;
static const float kSmallestStep = 0.2f; // of the whole one
static const float kWallPush = 0.15f;
static const uint kNoFloorBehavior = 1 << 8;
static const float kSamePoint = 0.0001f;
static const float kOppositeNormals = -0.98f;
static const float kFloorBelow = 0.04f;
static const float kEdgeMargin = 0.02f;

CPhysicsSteppedMoverCollider::CPhysicsSteppedMoverCollider(EGroundReaction reaction, float maxUpVelocity)
: mGroundReaction(reaction), mMaxUpVelocity(maxUpVelocity) {}

CPhysicsSteppedMoverCollider::CPhysicsSteppedMoverCollider(CInputStream& in)
: mGroundReaction(EGroundReaction(in.ReadUint32())), mMaxUpVelocity(in.ReadReal32()) {}

CAABox CPhysicsSteppedMoverCollider::PredictMotionBounds(const CPhysicsWorld& world, const CPhysicsState& state,
                                                         float dt) const {
  const rstl::ncrc_ptr< CCollidableObject > shape = state.GetCollisionObject();
  CAABox bounds = shape->GetTransformedAABox(state.GetTransform());
  const CPhysicsMotionState motion = state.GetMovementIntegrator()->PredictMotion(
      world, state, dt, IPhysicsMovementIntegrator::kAEM_YesWithForces);
  const CAABox end = shape->GetTransformedAABox(motion.GetTargetTransform());
  bounds.AccumulateBounds(end.GetMinPoint());
  bounds.AccumulateBounds(end.GetMaxPoint());
  return bounds;
}

static inline void limit_up_velocity(CPhysicsState& state, float max) {
  const float up = state.GetVelocity().GetY();
  if (up > max) {
    state.SetVelocity(state.GetVelocity() * (max / up));
  }
}

void CPhysicsSteppedMoverCollider::MoveObject(const CPhysicsWorld& world, CPhysicsSimulationObject& object) const {
  const float dt = world.GetScaledTimeStep();
  CPhysicsState& state = object.SimulationState();
  const CVector3f startTranslation = state.GetTranslation();
  const CQuaternion startRotation = state.GetRotation();
  const CVector3f startVelocity = state.GetVelocity();
  const CTransform4f start = state.GetTransform();
  const IPhysicsMovementIntegrator& integrator = *state.GetMovementIntegrator();
  integrator.PreApplyForces(world, state, world.GetScaledTimeStep());
  limit_up_velocity(state, mMaxUpVelocity);
  state.ClearLastCollisionInfo();
  TPhysicsObjectId ground = kInvalidPhysicsObjectId;
  state.SetObjectState(CPhysicsState::kOS_OffGround);
  float remaining = dt - DoMovementStep(world, object, dt, false, true, state.WorkingLastCollisionInfo(), ground);

  CVector3f velocity = state.GetVelocity();
  bool moved = false;
  bool stuck = false;
  int sameVelocity = 0;
  for (int round = 0; round < kMaxRounds && remaining > kNothingLeft; ++round) {
    if (mGroundReaction == kGR_Unknown0 && state.GetObjectState() != CPhysicsState::kOS_OffGround) {
      break;
    }
    moved = true;
    CCollisionInfoList list;
    const float time = DoMovementStep(world, object, remaining, stuck, false, list, ground);
    remaining -= time;
    if (round >= kRoundsBeforeGivingUp && __builtin_fabsf(time) < kNothingLeft) {
      break;
    }
    if (close_enough(velocity, state.GetVelocity(), kSameVelocity)) {
      stuck = true;
      if (sameVelocity++ > 0) {
        break;
      }
    }
    velocity = state.GetVelocity();
  }

  if (ground != kInvalidPhysicsObjectId) {
    state.SetRiderController(ground);
  }
  if (!(__builtin_fabsf(remaining) < kNothingLeft) || stuck) {
    if (!CPhysicsCollisionFailsafe::DoCollisionFailsafe(world, object) &&
        __builtin_fabsf(remaining - world.GetScaledTimeStep()) < kNothingLeft) {
      state.SetVelocity(CVector3f::skZeroVector);
    }
  }
  CTransform4f safe = CTransform4f::skIdentity;
  if (CPhysicsCollisionFailsafe::DoTunnelingFailsafe(world, object, start, state.GetTransform(), safe)) {
    state.SetTranslation(safe.GetTranslation());
  }
  integrator.PostApplyForces(world, state, world.GetScaledTimeStep());
  if (moved) {
    state.SetPreviousTranslation(startTranslation);
    state.SetPreviousRotation(startRotation);
    state.SetPreviousVelocity(startVelocity);
  }
}

static inline float near_zero_is_zero(float v) { return __builtin_fabsf(v) < 2.f * FLT_EPSILON ? 0.f : v; }

// Halves the way until nothing is hit or the step is small enough, then takes what is hit into account.
float CPhysicsSteppedMoverCollider::DoMovementStep(const CPhysicsWorld& world, CPhysicsSimulationObject& object,
                                                   float dt, bool stuck, bool first, CCollisionInfoList& list,
                                                   TPhysicsObjectId& ground) const {
  CPhysicsState& state = object.SimulationState();
  const IPhysicsMovementIntegrator& integrator = *state.GetMovementIntegrator();
  const IPhysicsMovementIntegrator::EApplyExtraMotion extra =
      first ? IPhysicsMovementIntegrator::kAEM_Yes : IPhysicsMovementIntegrator::kAEM_No;
  if (!first && __builtin_fabsf(dt - world.GetScaledTimeStep()) < kNothingLeft) {
    list.Clear();
    bool touches = false;
    {
      CCollisionInfoList found;
      limit_up_velocity(state, mMaxUpVelocity);
      const CPhysicsMotionState motion =
          integrator.PredictMotion(world, state, 0.f, IPhysicsMovementIntegrator::kAEM_No);
      const IPhysicsCollisionResultFilter& resultFilter = *state.GetCollisionResultFilter();
      touches = NPhysicsSimulationUtils::CheckCollision(world, object, motion.GetTargetTransform(), found) &&
                resultFilter.Filter(world, 0x12, motion, object.GetId(), found, list);
    }
    if (touches) {
      CPhysicsCollisionFailsafe::DoCollisionFailsafe(world, object);
    }
  }

  limit_up_velocity(state, mMaxUpVelocity);
  const CPhysicsMotionState whole = integrator.PredictMotion(world, state, dt, extra);
  CPhysicsMotionState motion = whole;
  const float rate = 1.f / dt;
  CPhysicsState::EObjectState objectState = state.GetObjectState();
  float time = dt;
  float step = dt;
  bool halved = false;
  bool again;
  do {
    if (__builtin_fabsf(step) < kNothingLeft) {
      break;
    }
    list.Clear();
    CCollisionInfoList found;
    const IPhysicsCollisionResultFilter& resultFilter = *state.GetCollisionResultFilter();
    const bool touches =
        NPhysicsSimulationUtils::CheckCollision(world, object, motion.GetTargetTransform(), found) &&
        resultFilter.Filter(world, 0, motion, object.GetId(), found, list);
    if (touches && step <= dt * kSmallestStep) {
      time -= step;
      const CPhysicsMotionState touching = motion;
      limit_up_velocity(state, mMaxUpVelocity);
      motion = integrator.PredictMotion(world, state, time, extra);
      if (__builtin_fabsf(time) < kNothingLeft && stuck) {
        // It can't move: the velocity it would have, and a sphere may turn.
        limit_up_velocity(state, mMaxUpVelocity);
        const CPhysicsMotionState end = integrator.PredictMotion(world, state, dt, extra);
        motion.SetVelocity(end.GetVelocity());
        motion.SetAngularVelocity(end.GetAngularVelocity());
        if (object.GetState().GetCollisionObject()->GetObjectType() == CCollidableObject::kOT_Sphere) {
          motion.SetRotation(end.GetRotation());
        }
      }
      CVector3f velocity = motion.GetVelocity();
      CVector3f momentumless = state.GetMomentumlessImpulse();
      CVector3f push = CVector3f::skZeroVector;
      TPhysicsObjectId rider = kInvalidPhysicsObjectId;
      bool onFloor = false;
      float mostPush = 0.f;
      for (const CCollisionInfo& info : list.GetInfos()) {
        const int count = info.GetImpactCount();
        for (int i = 0; i < count; ++i) {
          const CCollisionImpact& impact = info.GetImpact(list, i);
          const CCollisionContact& theirs = impact.GetOtherContact(object.GetId());
          CVector3f from = state.GetTranslation();
          if (state.GetRiderController() != kInvalidPhysicsObjectId &&
              theirs.GetPhysicsObjectId() == state.GetRiderController()) {
            from += NPhysicsUtils::get_rider_controller_offset(world, state);
          }
          const CVector3f normal(near_zero_is_zero(theirs.GetNormal().GetX()),
                                 near_zero_is_zero(theirs.GetNormal().GetY()),
                                 near_zero_is_zero(theirs.GetNormal().GetZ()));
          const float away = CVector3f::Dot(whole.GetTranslation() - from, normal);
          if (!(away <= 0.f) || !IsGoodCollision(object, theirs, i, list, motion.GetTranslation())) {
            continue;
          }
          if (NCollisionUtils::is_floor(theirs.GetMaterial(), theirs.GetNormal()) &&
              (theirs.GetMaterial().GetBehaviors() & kNoFloorBehavior) == 0) {
            const CPhysicsObject* floor = world.GetPhysicsObjectById(theirs.GetPhysicsObjectId());
            if (floor != nullptr && floor->GetType() != NPhysicsTypes::kOT_Static &&
                floor->GetType() != NPhysicsTypes::kOT_Unknown3 &&
                static_cast< const CPhysicsSimulationObject* >(floor)->GetSimulationState().CanBeRidden()) {
              rider = floor->GetId();
            }
            onFloor = true;
          }
          if (!(away < 0.f)) {
            continue;
          }
          if (mImpactResponse.valid()) {
            (*mImpactResponse)(world, object.GetId(), state, found, impact, momentumless, velocity);
            continue;
          }
          CUnitVector3f surface = AsUnitVector(normal);
          const CCollidableObject::EObjectType shape = object.GetState().GetCollisionObject()->GetObjectType();
          if ((shape == CCollidableObject::kOT_Sphere || shape == CCollidableObject::kOT_Capsule) &&
              theirs.GetType() == CCollisionContact::kCT_Edge) {
            surface = -impact.GetContact(object.GetId()).GetNormal();
          }
          momentumless += NPhysicsUtils::calculate_surface_momentumless_impulse(surface, momentumless);
          if (!NCollisionUtils::is_floor(theirs.GetMaterial(), surface)) {
            // Away from the wall it flies into the fastest.
            const CVector3f wallPush = surface * state.GetMass() * rate * kWallPush;
            const float into = CVector3f::Dot(wallPush, state.GetVelocity());
            if (into > mostPush) {
              mostPush = into;
              push = wallPush;
            }
          }
          const float friction = NPhysicsUtils::get_surface_friction(state, theirs.GetMaterial(), surface);
          const float restitution = NPhysicsUtils::get_surface_restitution(state, theirs.GetMaterial(), surface);
          velocity += NPhysicsUtils::calculate_surface_collision_impulse_with_static(surface, velocity, restitution,
                                                                                     friction);
        }
      }
      if (onFloor) {
        const bool newlyOnGround = state.GetObjectState() != CPhysicsState::kOS_OnGround;
        const bool isOnGround =
            mGroundCheck.valid()
                ? !newlyOnGround || (*mGroundCheck)(world, object.GetId(), touching, motion, found)
                : !newlyOnGround ||
                      IsAboveFloor(world, object, state.GetTranslation(), motion.GetTargetTransform());
        if (isOnGround) {
          ground = rider;
          objectState = CPhysicsState::kOS_OnGround;
        }
      }
      // As much as there is room for.
      CCollisionInfoList& last = state.LastCollisionInfo();
      if (&last != &list && last.GetPointCount() + list.GetPointCount() <= 64 &&
          last.GetImpacts().size() + list.GetImpacts().size() <= 20) {
        for (const CCollisionInfo& info : list.GetInfos()) {
          NPhysicsUtils::copy_collision_info(list, info, last);
        }
      }
      state.SetMomentumlessImpulse(push + momentumless);
      motion.SetVelocity(velocity);
      again = false;
    } else if (touches || halved) {
      step *= 0.5f;
      time = touches ? time - step : time + step;
      limit_up_velocity(state, mMaxUpVelocity);
      motion = integrator.PredictMotion(world, state, time, extra);
      halved = true;
      again = true;
    } else {
      halved = false;
      again = false;
    }
  } while (again);

  if (state.GetObjectState() != objectState) {
    state.SetObjectState(objectState);
  }
  state.ApplyMotionState(motion);
  state.SetAngularImpulse(CAxisAngle::ZeroRotation());
  state.SetImpulse(CVector3f::skZeroVector);
  return time;
}

// Not if it pushes against another edge along the same line, nor an edge beyond the capsule's middle.
bool CPhysicsSteppedMoverCollider::IsGoodCollision(const CPhysicsSimulationObject& object,
                                                   const CCollisionContact& contact, int impact,
                                                   const CCollisionInfoList& list, const CVector3f& position) const {
  for (const CCollisionImpact& other : list.GetImpacts()) {
    if (&other - list.GetImpacts().data() == impact) {
      continue;
    }
    const CCollisionContact& theirs = other.GetOtherContact(object.GetId());
    if (theirs.GetType() != CCollisionContact::kCT_Edge || contact.GetType() != CCollisionContact::kCT_Edge) {
      continue;
    }
    const CEdge theirEdge = theirs.GetCollisionEdge(list);
    const CEdge edge = contact.GetCollisionEdge(list);
    const CVector3f along = theirEdge.GetBackward();
    if (!close_enough(CVector3f::Cross(along, edge.GetBackward()), CVector3f::skZeroVector, kSamePoint)) {
      continue;
    }
    const CVector3f point =
        close_enough(theirEdge.GetEnd(), edge.GetStart(), kSamePoint) ? edge.GetEnd() : edge.GetStart();
    if (close_enough(CVector3f::Cross(along, point - theirEdge.GetEnd()), CVector3f::skZeroVector, kSamePoint) &&
        CVector3f::Dot(theirs.GetNormal(), contact.GetNormal()) < kOppositeNormals) {
      return false;
    }
  }

  if (contact.GetType() == CCollisionContact::kCT_Edge &&
      object.GetState().GetCollisionObject()->GetObjectType() == CCollidableObject::kOT_Capsule) {
    const CCapsule& capsule =
        static_cast< const CCollidableCapsule& >(*object.GetState().GetCollisionObject()).GetCapsule();
    const CEdge edge = contact.GetCollisionEdge(list);
    if (NCollisionUtils::is_floor(contact.GetMaterial(), contact.GetNormal())) {
      const float bottom =
          position.GetY() + CMath::FastMin(capsule.GetPointA().GetY(), capsule.GetPointB().GetY());
      if (edge.GetEnd().GetY() > bottom || edge.GetStart().GetY() > bottom) {
        return false;
      }
    } else if (NCollisionUtils::is_ceiling(contact.GetMaterial(), contact.GetNormal())) {
      const float top = position.GetY() + CMath::FastMax(capsule.GetPointA().GetY(), capsule.GetPointB().GetY());
      if (edge.GetEnd().GetY() < top || edge.GetStart().GetY() < top) {
        return false;
      }
    }
  }
  return true;
}

// Whether a capsule's lower end would touch a floor on the way down from the position.
bool CPhysicsSteppedMoverCollider::IsAboveFloor(const CPhysicsWorld& world, const CPhysicsSimulationObject& object,
                                                const CVector3f& position, const CTransform4f& xf) const {
  if (object.GetState().GetCollisionObject()->GetObjectType() != CCollidableObject::kOT_Capsule) {
    return true;
  }
  const CCapsule& capsule =
      static_cast< const CCollidableCapsule& >(*object.GetState().GetCollisionObject()).GetCapsule();
  float distance = CMath::FastMax(position.GetY() - xf.GetTranslation().GetY(), kFloorBelow);
  CCollisionInfoList list;
  CCollisionInfoList filtered;
  const float speed = distance / world.GetScaledTimeStep();
  const IPhysicsCollisionResultFilter& resultFilter = *object.GetSimulationState().GetCollisionResultFilter();
  const CPhysicsMotionState motion(position, CQuaternion::FromMatrix(xf), CVector3f::skDownVector * speed,
                                   CAxisAngle::ZeroRotation());
  CCollidableSphere shape(object.GetScriptObjectId(), object.GetState().GetCollisionMaterial(),
                          CSphere(capsule.GetPointB(), capsule.GetRadius()), CCollidableSphere::kTB_Unknown0);
  shape.SetPhysicsObjectId(object.GetId());
  if (NPhysicsSimulationUtils::CheckSweptCollision(world, object.GetNearList(), object, shape, xf,
                                                   AsUnitVector(CVector3f::skDownVector), list,
                                                   distance) != NCollisionRayCast::kRR_Miss &&
      resultFilter.Filter(world, 1, motion, object.GetId(), list, filtered)) {
    for (const CCollisionInfo& info : filtered.GetInfos()) {
      const int count = info.GetImpactCount();
      for (int i = 0; i < count; ++i) {
        const CCollisionContact& theirs = info.GetImpact(filtered, i).GetOtherContact(object.GetId());
        if (NCollisionUtils::is_floor(theirs.GetMaterial(), theirs.GetNormal())) {
          return true;
        }
      }
    }
  }
  return false;
}

// Not a floor or a ceiling that lies behind a wall and not beyond its end.
bool CPhysicsSteppedMoverCollider::IsGoodCollision(const CPhysicsSimulationObject& object,
                                                   const CCollisionContact& contact,
                                                   const CCollisionInfoList& list) const {
  const bool isFloor = NCollisionUtils::is_floor(contact.GetMaterial(), contact.GetNormal());
  const bool isCeiling = NCollisionUtils::is_ceiling(contact.GetMaterial(), contact.GetNormal());
  if (!isFloor && !isCeiling) {
    return true;
  }
  for (const CCollisionImpact& impact : list.GetImpacts()) {
    const CCollisionContact& wall = impact.GetOtherContact(object.GetId());
    if (!NCollisionUtils::is_wall(wall.GetMaterial(), wall.GetNormal())) {
      continue;
    }
    const float wallDistance = CVector3f::Dot(wall.GetNormal(), wall.GetCollisionPoint(list));
    float top = -FLT_MAX;
    float bottom = FLT_MAX;
    for (int i = 0; i < wall.GetPointCount(); ++i) {
      const float y = wall.GetContactPoint(list, i).GetY();
      top = CMath::FastMax(top, y);
      bottom = CMath::FastMin(bottom, y);
    }
    bool behind = true;
    for (int i = 0; i < contact.GetPointCount(); ++i) {
      const CVector3f& point = contact.GetContactPoint(list, i);
      if (CVector3f::Dot(wall.GetNormal(), point) - wallDistance > kSamePoint ||
          (isFloor && point.GetY() + kEdgeMargin > top) || (isCeiling && point.GetY() - kEdgeMargin < bottom)) {
        behind = false;
        break;
      }
    }
    if (behind) {
      return false;
    }
  }
  return true;
}

void CPhysicsSteppedMoverCollider::PutTo(COutputStream& out) const {
  kType.PutTo(out);
  out.WriteUint32(mGroundReaction);
  out.WriteReal32(mMaxUpVelocity);
}

void CPhysicsSteppedMoverCollider::SetGroundCheckCallback(const ground_check& callback) { mGroundCheck = callback; }

void CPhysicsSteppedMoverCollider::ClearGroundCheckCallback() { mGroundCheck.clear(); }

void CPhysicsSteppedMoverCollider::SetGroundReaction(EGroundReaction reaction) { mGroundReaction = reaction; }

void CPhysicsSteppedMoverCollider::SetImpactResponseCallback(const impact_response& callback) {
  mImpactResponse = callback;
}

void CPhysicsSteppedMoverCollider::ClearImpactResponseCallback() { mImpactResponse.clear(); }

void CPhysicsSteppedMoverCollider::SetMaximumPositiveVerticalVelocity(float velocity) { mMaxUpVelocity = velocity; }
