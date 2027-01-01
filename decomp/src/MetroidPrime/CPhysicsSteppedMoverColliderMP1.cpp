#include "MetroidPrime/CPhysicsSteppedMoverColliderMP1.hpp"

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
static const float kSmallestStep = 0.05f; // of the whole one
static const float kGroundBelow = 0.1f;
static const float kFalling = -0.75f;
static const float kNotFallen = -0.001f;
static const uint kNoFloorBehavior = 1 << 8;
static const float kSamePoint = 0.0001f;
static const float kOppositeNormals = -0.98f;
static const float kFloorBelow = 0.04f;
static const float kInFront = 0.0001f;
static const float kBoxEdge = 0.03f;

CPhysicsSteppedMoverColliderMP1::CPhysicsSteppedMoverColliderMP1(EGroundReaction reaction, float maxUpVelocity)
: mGroundReaction(reaction), mMaxUpVelocity(maxUpVelocity) {}

CPhysicsSteppedMoverColliderMP1::CPhysicsSteppedMoverColliderMP1(CInputStream& in)
: mGroundReaction(EGroundReaction(in.ReadUint32())), mMaxUpVelocity(in.ReadReal32()) {}

CAABox CPhysicsSteppedMoverColliderMP1::PredictMotionBounds(const CPhysicsWorld& world, const CPhysicsState& state,
                                                         float dt) const {
  const rstl::ncrc_ptr< CCollidableObject > shape = state.GetCollisionObject();
  CAABox bounds = shape->GetTransformedAABox(state.GetTransform());
  const CPhysicsMotionState motion = state.GetMovementIntegrator()->PredictMotion(
      world, state, dt, IPhysicsMovementIntegrator::kAEM_YesWithForces);
  const CAABox end = shape->GetTransformedAABox(motion.GetTargetTransform());
  bounds.AccumulateBounds(end.GetMinPoint());
  bounds.AccumulateBounds(end.GetMaxPoint());
  bounds.AccumulateBounds(bounds.GetMinPoint() + CVector3f(0.f, -kGroundBelow, 0.f));
  bounds = bounds.MakePaddedAABox(CVector3f(0.5f, 0.5f, 0.5f));
  return bounds;
}

static inline void limit_up_velocity(CPhysicsState& state, float max) {
  const float up = state.GetVelocity().GetY();
  if (up > max) {
    state.SetVelocity(state.GetVelocity() * (max / up));
  }
}

void CPhysicsSteppedMoverColliderMP1::MoveObject(const CPhysicsWorld& world, CPhysicsSimulationObject& object) const {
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
    // It should be falling but isn't.
    const float up = state.GetVelocity().GetY();
    const float moved = state.GetTranslation().GetY() - startTranslation.GetY();
    if (startVelocity.GetY() < kFalling && up < startVelocity.GetY() && moved > kNotFallen) {
      state.SetVelocity(CVector3f(state.GetVelocity().GetX(), 0.f, state.GetVelocity().GetZ()));
    }
  }
  CTransform4f safe = CTransform4f::skIdentity;
  if (CPhysicsCollisionFailsafe::DoTunnelingFailsafe(world, object, start, state.GetTransform(), safe)) {
    state.SetTranslation(safe.GetTranslation());
    state.SetVelocity(CVector3f::skZeroVector);
  }
  integrator.PostApplyForces(world, state, world.GetScaledTimeStep());
  if (moved) {
    state.SetPreviousTranslation(startTranslation);
    state.SetPreviousRotation(startRotation);
    state.SetPreviousVelocity(startVelocity);
  }
}

static inline float near_zero_is_zero(float v) { return __builtin_fabsf(v) < 2.f * FLT_EPSILON ? 0.f : v; }

// Looks for the last place where nothing is hit, then takes what is hit right after it into account.
float CPhysicsSteppedMoverColliderMP1::DoMovementStep(const CPhysicsWorld& world, CPhysicsSimulationObject& object,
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
  CPhysicsState::EObjectState objectState = state.GetObjectState();
  list.Clear();
  float time = dt;
  bool onFloor = false;
  if (NPhysicsSimulationUtils::CheckCollision_Boolean_NoPostFilter(world, object, motion.GetTargetTransform())) {
    CPhysicsMotionState touching = motion;
    float step = dt * 0.5f;
    time = dt - step;
    CPhysicsMotionState free = integrator.PredictMotion(world, state, 0.f, extra);
    while (step > dt * kSmallestStep) {
      motion = integrator.PredictMotion(world, state, time, extra);
      if (NPhysicsSimulationUtils::CheckCollision_Boolean_NoPostFilter(world, object, motion.GetTargetTransform())) {
        touching = motion;
        time += step * -0.5f;
      } else {
        free = motion;
        time += step * 0.5f;
      }
      step *= 0.5f;
    }
    if (NPhysicsSimulationUtils::CheckCollision(world, object, touching.GetTargetTransform(), list)) {
      motion = free;
      if (__builtin_fabsf(time) < kNothingLeft && stuck) {
        // It can't move: the velocity it would have.
        limit_up_velocity(state, mMaxUpVelocity);
        const CPhysicsMotionState end = integrator.PredictMotion(world, state, dt, extra);
        motion.SetVelocity(end.GetVelocity());
        motion.SetAngularVelocity(end.GetAngularVelocity());
      }
      CVector3f velocity = motion.GetVelocity();
      CVector3f momentumless = state.GetMomentumlessImpulse();
      TPhysicsObjectId rider = kInvalidPhysicsObjectId;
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
          CVector3f normal(near_zero_is_zero(theirs.GetNormal().GetX()),
                           near_zero_is_zero(theirs.GetNormal().GetY()),
                           near_zero_is_zero(theirs.GetNormal().GetZ()));
          if (theirs.HasX38()) {
            normal = theirs.GetX38();
          }
          if (!(CVector3f::Dot(whole.GetTranslation() - from, normal) <= 0.f)) {
            continue;
          }
          if (NCollisionUtils::is_floor(theirs.GetMaterial(), AsUnitVector(normal)) &&
              (theirs.GetMaterial().GetBehaviors() & kNoFloorBehavior) == 0) {
            const CPhysicsObject* floor = world.GetPhysicsObjectById(theirs.GetPhysicsObjectId());
            if (floor != nullptr && floor->GetType() != NPhysicsTypes::kOT_Static &&
                floor->GetType() != NPhysicsTypes::kOT_Unknown3 &&
                static_cast< const CPhysicsSimulationObject* >(floor)->GetSimulationState().CanBeRidden()) {
              rider = floor->GetId();
            }
            onFloor = true;
          }
          if (mImpactResponse.valid()) {
            CVector3f force = state.GetForce();
            (*mImpactResponse)(world, object.GetId(), state, touching.GetTargetTransform(), list, impact, force,
                               momentumless, velocity);
            state.SetForce(force);
            continue;
          }
          CUnitVector3f surface = AsUnitVector(normal);
          const CCollidableObject::EObjectType shape = object.GetState().GetCollisionObject()->GetObjectType();
          if ((shape == CCollidableObject::kOT_Sphere || shape == CCollidableObject::kOT_Capsule) &&
              theirs.GetType() == CCollisionContact::kCT_Edge) {
            surface = -impact.GetContact(object.GetId()).GetNormal();
          }
          momentumless += NPhysicsUtils::calculate_surface_momentumless_impulse(surface, momentumless);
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
                ? !newlyOnGround || (*mGroundCheck)(world, object, state, touching, free, list)
                : !newlyOnGround ||
                      IsAboveFloor(world, object, state.GetTranslation(), motion.GetTargetTransform());
        if (isOnGround) {
          ground = rider;
          objectState = CPhysicsState::kOS_OnGround;
        }
      }
      CCollisionInfoList& last = state.LastCollisionInfo();
      if (&last != &list) {
        NPhysicsUtils::copy_collision_info_list_into(list, last);
      }
      state.SetMomentumlessImpulse(momentumless);
      motion.SetVelocity(velocity);
    } else {
      motion = touching;
    }
  }
  // On the way up the ground may still be right below.
  if (!onFloor && objectState != CPhysicsState::kOS_OnGround && motion.GetVelocity().GetY() > 0.f &&
      mGroundCheck.valid()) {
    CPhysicsMotionState lower = motion;
    lower.SetTranslation(motion.GetTranslation() + CVector3f::skDownVector * kGroundBelow);
    if (state.GetObjectState() != CPhysicsState::kOS_OnGround &&
        (*mGroundCheck)(world, object, state, lower, motion, list)) {
      objectState = CPhysicsState::kOS_OnGround;
    }
  }

  if (state.GetObjectState() != objectState) {
    state.SetObjectState(objectState);
  }
  state.ApplyMotionState(motion);
  state.SetAngularImpulse(CAxisAngle::ZeroRotation());
  state.SetImpulse(CVector3f::skZeroVector);
  return time;
}

static inline bool is_in_front(const CCollisionInfoList& list, const CCollisionContact& contact,
                               const CVector3f& point, const CUnitVector3f& normal) {
  bool inFront = false;
  for (int i = 0; i < contact.GetPointCount() && !inFront; ++i) {
    inFront |= CVector3f::Dot(contact.GetContactPoint(list, i) - point, normal) > kInFront;
  }
  return inFront;
}

// Not if it pushes against another edge along the same line, lies behind another surface, or is beyond the shape's middle.
bool CPhysicsSteppedMoverColliderMP1::IsGoodCollision(const CPhysicsSimulationObject& object,
                                                      const CCollisionContact& contact, int impact,
                                                      const CCollisionInfoList& list, const CVector3f& position) const {
  const CVector3f& ownPoint = contact.GetCollisionPoint(list);
  for (const CCollisionImpact& other : list.GetImpacts()) {
    if (&other - list.GetImpacts().data() == impact) {
      continue;
    }
    const CCollisionContact& theirs = other.GetOtherContact(object.GetId());
    if (theirs.GetType() == CCollisionContact::kCT_Edge && contact.GetType() == CCollisionContact::kCT_Edge) {
      const CEdge theirEdge = theirs.GetCollisionEdge(list);
      const CEdge edge = contact.GetCollisionEdge(list);
      const CVector3f along = theirEdge.GetBackward();
      if (close_enough(CVector3f::Cross(along, edge.GetBackward()), CVector3f::skZeroVector, kSamePoint)) {
        const CVector3f point =
            close_enough(theirEdge.GetEnd(), edge.GetStart(), kSamePoint) ? edge.GetEnd() : edge.GetStart();
        if (close_enough(CVector3f::Cross(along, point - theirEdge.GetEnd()), CVector3f::skZeroVector, kSamePoint)) {
          if (CVector3f::Dot(theirs.GetNormal(), contact.GetNormal()) < kOppositeNormals) {
            return false;
          }
          continue;
        }
      }
    }
    if (is_in_front(list, theirs, ownPoint, contact.GetNormal()) &&
        !is_in_front(list, contact, theirs.GetCollisionPoint(list), theirs.GetNormal())) {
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

  // A box that touches more than one kind of surface: only the ones at its own bottom or top.
  if (object.GetState().GetCollisionObject()->GetObjectType() == CCollidableObject::kOT_AABox &&
      (NCollisionUtils::is_floor(contact.GetMaterial(), contact.GetNormal()) ||
       NCollisionUtils::is_ceiling(contact.GetMaterial(), contact.GetNormal()))) {
    bool anyFloor = false;
    bool anyWall = false;
    bool anyCeiling = false;
    for (const CCollisionImpact& other : list.GetImpacts()) {
      if (&other - list.GetImpacts().data() == impact) {
        continue;
      }
      const CCollisionContact& theirs = other.GetOtherContact(object.GetId());
      anyFloor = anyFloor || NCollisionUtils::is_floor(theirs.GetMaterial(), theirs.GetNormal());
      anyWall = anyWall || NCollisionUtils::is_wall(theirs.GetMaterial(), theirs.GetNormal());
      anyCeiling = anyCeiling || NCollisionUtils::is_ceiling(theirs.GetMaterial(), theirs.GetNormal());
    }
    if (NCollisionUtils::is_floor(contact.GetMaterial(), contact.GetNormal()) && (anyWall || anyCeiling)) {
      const float bottom = object.GetState()
                               .GetCollisionObject()
                               ->GetAABox()
                               .GetTransformedAABox(CTransform4f::Translate(position))
                               .GetCenterBottom()
                               .GetY() +
                           kBoxEdge;
      bool atBottom = false;
      for (int i = 0; i < contact.GetPointCount() && !atBottom; ++i) {
        atBottom |= contact.GetContactPoint(list, i).GetY() < bottom;
      }
      if (!atBottom) {
        return false;
      }
    }
    if (NCollisionUtils::is_ceiling(contact.GetMaterial(), contact.GetNormal()) && (anyWall || anyFloor)) {
      const float top = object.GetState()
                            .GetCollisionObject()
                            ->GetAABox()
                            .GetTransformedAABox(CTransform4f::Translate(position))
                            .GetCenterTop()
                            .GetY() -
                        kBoxEdge;
      bool atTop = false;
      for (int i = 0; i < contact.GetPointCount() && !atTop; ++i) {
        atTop |= contact.GetContactPoint(list, i).GetY() > top;
      }
      if (!atTop) {
        return false;
      }
    }
  }
  return true;
}

// Whether a capsule's lower end would touch a floor on the way down from the position.
bool CPhysicsSteppedMoverColliderMP1::IsAboveFloor(const CPhysicsWorld& world, const CPhysicsSimulationObject& object,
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

void CPhysicsSteppedMoverColliderMP1::PutTo(COutputStream& out) const {
  kType.PutTo(out);
  out.WriteUint32(mGroundReaction);
  out.WriteReal32(mMaxUpVelocity);
}

void CPhysicsSteppedMoverColliderMP1::SetGroundCheckCallback(const ground_check& callback) { mGroundCheck = callback; }

void CPhysicsSteppedMoverColliderMP1::ClearGroundCheckCallback() { mGroundCheck.clear(); }

void CPhysicsSteppedMoverColliderMP1::SetGroundReaction(EGroundReaction reaction) { mGroundReaction = reaction; }

void CPhysicsSteppedMoverColliderMP1::SetImpactResponseCallback(const impact_response& callback) {
  mImpactResponse = callback;
}

void CPhysicsSteppedMoverColliderMP1::ClearImpactResponseCallback() { mImpactResponse.clear(); }

void CPhysicsSteppedMoverColliderMP1::SetMaximumPositiveVerticalVelocity(float velocity) { mMaxUpVelocity = velocity; }
