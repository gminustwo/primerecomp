#include "Kyoto/Physics/CPhysicsCapsuleGroundMoverCollider.hpp"

#include "Collision/CCollidableCapsule.hpp"
#include "Collision/CCollidableSphere.hpp"
#include "Collision/CCollisionInfoList.hpp"
#include "Collision/NCollisionUtils.hpp"
#include "Kyoto/CFourCC.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Physics/CPhysicsCollisionFailsafe.hpp"
#include "Kyoto/Physics/CPhysicsMotionState.hpp"
#include "Kyoto/Physics/CPhysicsSimulationObject.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/Physics/IPhysicsCollisionResultFilter.hpp"
#include "Kyoto/Physics/IPhysicsMovementIntegrator.hpp"
#include "Kyoto/Physics/NPhysicsSimulationUtils.hpp"
#include "Kyoto/Physics/NPhysicsUtils.hpp"

#include <float.h>

static const CFourCC kType('C', 'A', 'P', 'S');

// The names of all these are guesses.
static const float kNothingLeft = 0.00001f; // of the time
static const int kMaxRounds = 6;
static const int kMaxStuck = 3;
static const float kSmallestStep = 0.2f; // of the whole one
static const float kSkin = 0.0002f;      // stays this far off the ground
static const float kSweepSkin = 0.001f;
static const float kFeelDown = 0.02f; // further than a step down
static const float kLargerRadius = 0.0001f;

CPhysicsCapsuleGroundMoverCollider::CPhysicsCapsuleGroundMoverCollider(float stepUp, float stepDown, float slopeUp,
                                                                       float slopeDown)
: mStepUp(stepUp), mStepDown(stepDown), mSlopeUp(slopeUp), mSlopeDown(slopeDown) {}

CPhysicsCapsuleGroundMoverCollider::CPhysicsCapsuleGroundMoverCollider(CInputStream& in)
: mStepUp(in.ReadReal32())
, mStepDown(in.ReadReal32())
, mSlopeUp(in.ReadReal32())
, mSlopeDown(in.ReadReal32()) {}

CAABox CPhysicsCapsuleGroundMoverCollider::PredictMotionBounds(const CPhysicsWorld& world, const CPhysicsState& state,
                                                        float dt) const {
  CAABox bounds = state.GetCollisionObject()->GetTransformedAABox(state.GetTransform());
  const CPhysicsMotionState motion = state.GetMovementIntegrator()->PredictMotion(
      world, state, dt, IPhysicsMovementIntegrator::kAEM_YesWithForces);
  const CAABox end = state.GetCollisionObject()->GetTransformedAABox(motion.GetTargetTransform());
  bounds.AccumulateBounds(end.GetMinPoint());
  bounds.AccumulateBounds(end.GetMaxPoint());
  const CVector3f& max = bounds.GetMaxPoint();
  bounds.AccumulateBounds(CVector3f(max.GetX(), max.GetY() + mStepUp, max.GetZ() + 0.f));
  const CVector3f& min = bounds.GetMinPoint();
  bounds.AccumulateBounds(CVector3f(min.GetX() + 0.f, min.GetY() - mStepDown, min.GetZ()));
  return bounds;
}

static inline const CCapsule& get_capsule(const CPhysicsSimulationObject& object) {
  return static_cast< const CCollidableCapsule& >(*object.GetState().GetCollisionObject()).GetCapsule();
}

static inline const CVector3f& get_lower_end(const CCapsule& capsule) {
  return capsule.GetPointA().GetY() < capsule.GetPointB().GetY() ? capsule.GetPointA() : capsule.GetPointB();
}

static inline CCollidableSphere make_sphere(const CPhysicsSimulationObject& object, const CVector3f& center,
                                            float radius) {
  return CCollidableSphere(object.GetScriptObjectId(), object.GetState().GetCollisionMaterial(),
                           CSphere(center, radius), CCollidableSphere::kTB_Unknown0);
}

static inline CPhysicsMotionState make_motion(const CTransform4f& xf, const CVector3f& velocity) {
  return CPhysicsMotionState(xf.GetTranslation(), CQuaternion::FromMatrix(xf), velocity, CAxisAngle::ZeroRotation());
}

static inline bool is_on_floor(const CCollisionContact& contact) {
  return NCollisionUtils::is_floor(contact.GetMaterial(), contact.GetNormal());
}

void CPhysicsCapsuleGroundMoverCollider::MoveObject(const CPhysicsWorld& world,
                                                    CPhysicsSimulationObject& object) const {
  const CCapsule& capsule = get_capsule(object);
  CPhysicsState& state = object.SimulationState();
  const IPhysicsMovementIntegrator& integrator = *state.GetMovementIntegrator();
  integrator.PreApplyForces(world, state, world.GetScaledTimeStep());
  float remaining = world.GetScaledTimeStep();
  const CPhysicsMotionState whole =
      integrator.PredictMotion(world, state, remaining, IPhysicsMovementIntegrator::kAEM_Yes);
  CPhysicsMotionState motion = whole;
  CCollisionInfoList& last = state.WorkingLastCollisionInfo();
  const IPhysicsCollisionResultFilter& resultFilter = *state.GetCollisionResultFilter();
  last.Clear();
  CTransform4f xf = whole.GetTargetTransform();
  // The first time as high as it is now.
  xf.SetTranslation(CVector3f(
      xf.GetTranslation().GetX(),
      integrator.PredictMotion(world, state, 0.f, IPhysicsMovementIntegrator::kAEM_Yes).GetTranslation().GetY(),
      xf.GetTranslation().GetZ()));
  int stuck = 0;
  for (int round = 0; round < kMaxRounds && stuck < kMaxStuck && remaining > FLT_EPSILON; ++round) {
    CCollisionInfoList filtered;
    CCollisionInfoList list;
    if (!NPhysicsSimulationUtils::CheckCollision(world, object, xf, list) ||
        !resultFilter.Filter(world, 8, whole, object.GetId(), list, filtered)) {
      break;
    }
    if (CanMoveUpAndDownFromPosition(world, object, xf, &xf) && IsOnFloor(filtered, object)) {
      break;
    }
    filtered.Clear();
    const float time = MoveAlongGroundStepped(world, object, capsule, filtered, remaining, xf);
    NPhysicsUtils::copy_collision_info_list_into(filtered, last);
    remaining -= time;
    if (__builtin_fabsf(time) < kNothingLeft) {
      ++stuck;
    }
    if (remaining > FLT_EPSILON && stuck < kMaxStuck) {
      motion = integrator.PredictMotion(world, state, remaining, IPhysicsMovementIntegrator::kAEM_Yes);
      xf = motion.GetTargetTransform();
    }
  }

  CTransform4f safe = CTransform4f::skIdentity;
  if (CPhysicsCollisionFailsafe::DoCollisionFailsafe(world, object, xf, safe)) {
    xf = safe;
    motion.SetTranslation(safe.GetTranslation());
  }
  if (last.GetInfos().empty()) {
    SnapToGround(world, object, capsule, xf, motion, last);
  } else {
    CCollisionInfoList list;
    SnapToGround(world, object, capsule, xf, motion, list);
    NPhysicsUtils::copy_collision_info_list_into(list, last);
  }
  CheckCollisionResults(world, object);
  state.LastCollisionInfo();
  integrator.PostApplyForces(world, state, world.GetScaledTimeStep());
}

// Whether it is free a step up or down from there: feels down with the lower end, then with the upper one.
bool CPhysicsCapsuleGroundMoverCollider::CanMoveUpAndDownFromPosition(const CPhysicsWorld& world,
                                                                      const CPhysicsSimulationObject& object,
                                                                      const CTransform4f& xf,
                                                                      CTransform4f* out) const {
  const CPhysicsState& state = object.GetSimulationState();
  const CVector3f move = xf.GetTranslation() - state.GetTranslation();
  const float stepDown = GetStepDownHeight(move);
  const float stepUp = GetStepUpHeight(move);
  CCollisionInfoList found;
  CCollisionInfoList filtered;
  const IPhysicsCollisionResultFilter& resultFilter = *state.GetCollisionResultFilter();
  const float inverse = ReciprocalEstimateF(world.GetScaledTimeStep());
  const CTransform4f raised = CTransform4f::Translate(CVector3f::skUpVector * stepUp);
  const CCapsule capsule =
      static_cast< const CCollidableCapsule& >(*object.GetState().GetCollisionObject()).GetTransformedCapsule(xf);
  float distance = stepUp + kSkin;
  float offset;
  const CCollidableSphere lower = make_sphere(object, get_lower_end(capsule), capsule.GetRadius());
  bool isHit = NPhysicsSimulationUtils::CheckSweptCollision(world, object.GetNearList(), object, lower, raised,
                                                            AsUnitVector(CVector3f::skDownVector), found, distance) != 0;
  if (isHit && !resultFilter.Filter(world, 0, make_motion(xf, CVector3f::skDownVector * (stepUp * inverse)),
                                    object.GetId(), found, filtered)) {
    isHit = false;
    distance = stepUp;
  }
  if (isHit) {
    offset = stepUp - distance + kSkin;
  } else {
    float downDistance = stepDown + kFeelDown;
    found.Clear();
    const CTransform4f raisedLess = CTransform4f::Translate(CVector3f::skUpVector * stepDown);
    const CCollidableSphere upper = make_sphere(
        object, capsule.GetPointA().GetY() > capsule.GetPointB().GetY() ? capsule.GetPointA() : capsule.GetPointB(),
        capsule.GetRadius());
    bool isDownHit = NPhysicsSimulationUtils::CheckSweptCollision(world, object.GetNearList(), object, upper,
                                                                  raisedLess, AsUnitVector(CVector3f::skDownVector), found,
                                                                  downDistance) != 0;
    if (isDownHit && !resultFilter.Filter(world, 0, make_motion(xf, CVector3f::skDownVector * (stepDown * inverse)),
                                          object.GetId(), found, filtered)) {
      isDownHit = false;
      downDistance = stepDown;
    }
    if (!isDownHit) {
      return false;
    }
    offset = -(stepUp - distance + kSkin); // the game's own: the distance of the first one
  }
  const CTransform4f moved = CTransform4f::Translate(CVector3f::skUpVector * offset) * xf;
  if (NPhysicsSimulationUtils::CheckCollision_Boolean(world, object, moved)) {
    return false;
  }
  if (out != nullptr) {
    *out = moved;
  }
  return true;
}

bool CPhysicsCapsuleGroundMoverCollider::IsOnFloor(const CCollisionInfoList& list,
                                                   const CPhysicsSimulationObject& object) const {
  for (const CCollisionInfo& info : list.GetInfos()) {
    const int count = info.GetImpactCount();
    for (int i = 0; i < count; ++i) {
      if (is_on_floor(info.GetImpact(list, i).GetOtherContact(object.GetId()))) {
        return true;
      }
    }
  }
  return false;
}

// Halves the way until it can get there, then takes the impulses of all walls too high to step on.
float CPhysicsCapsuleGroundMoverCollider::MoveAlongGroundStepped(const CPhysicsWorld& world,
                                                                 CPhysicsSimulationObject& object,
                                                                 const CCapsule& capsule, CCollisionInfoList& list,
                                                                 float dt, CTransform4f& xf) const {
  CPhysicsState& state = object.SimulationState();
  const IPhysicsMovementIntegrator& integrator = *state.GetMovementIntegrator();
  float step = dt * 0.5f;
  const float smallest = dt * kSmallestStep;
  const CPhysicsMotionState start =
      integrator.PredictMotion(world, state, 0.f, IPhysicsMovementIntegrator::kAEM_Yes);
  const CPhysicsMotionState half =
      integrator.PredictMotion(world, state, step, IPhysicsMovementIntegrator::kAEM_Yes);
  CPhysicsMotionState motion = half;
  float time = step;
  list.Clear();
  bool again = true;
  while (again && !(__builtin_fabsf(step) < kNothingLeft)) {
    CTransform4f target = motion.GetTargetTransform();
    target.SetTranslation(CVector3f(target.GetTranslation().GetX(), start.GetTranslation().GetY(),
                                    target.GetTranslation().GetZ()));
    CCollisionInfoList found;
    CCollisionInfoList filtered;
    const IPhysicsCollisionResultFilter& resultFilter = *state.GetCollisionResultFilter();
    const bool isBlocked = NPhysicsSimulationUtils::CheckCollision(world, object, target, found) &&
                           resultFilter.Filter(world, 0, motion, object.GetId(), found, filtered) &&
                           !(IsOnFloor(filtered, object) &&
                             CanMoveUpAndDownFromPosition(world, object, target, nullptr));
    if (!isBlocked) {
      step *= 0.5f;
      time += step;
    } else if (!(step <= smallest)) {
      step *= 0.5f;
      time -= step;
    } else {
      again = false;
    }
    if (again) {
      motion = integrator.PredictMotion(world, state, time, IPhysicsMovementIntegrator::kAEM_Yes);
      continue;
    }

    time -= step;
    motion = integrator.PredictMotion(world, state, time, IPhysicsMovementIntegrator::kAEM_Yes);
    xf = motion.GetTargetTransform();
    NPhysicsUtils::copy_collision_info_list_into(filtered, list);
    CVector3f momentumless = CVector3f::skZeroVector;
    CVector3f stateMomentumless = state.GetMomentumlessImpulse();
    CVector3f velocity = half.GetVelocity();
    CVector3f impulse = CVector3f::skZeroVector;
    const CVector3f move = half.GetTranslation() - state.GetTranslation();
    const float stepUp = GetStepUpHeight(move);
    const float bottom =
        CMath::FastMin(capsule.GetPointA().GetY(), capsule.GetPointB().GetY()) - capsule.GetRadius();
    CVector3f along = CVector3f::skZeroVector;
    if (IsIntractableCollision(world, object, filtered, move, along)) {
      const CVector3f kept = along * CVector3f::Dot(along, stateMomentumless);
      const CVector3f keptVelocity = along * CVector3f::Dot(along, motion.GetVelocity());
      momentumless += kept - stateMomentumless;
      impulse = keptVelocity - motion.GetVelocity();
      stateMomentumless = kept;
      velocity = keptVelocity;
    } else {
      const float highest = target.GetTranslation().GetY() + (stepUp + bottom);
      for (const CCollisionInfo& info : filtered.GetInfos()) {
        const int count = info.GetImpactCount();
        for (int i = 0; i < count; ++i) {
          const CCollisionContact& theirs = info.GetImpact(filtered, i).GetOtherContact(object.GetId());
          if (is_on_floor(theirs)) {
            continue;
          }
          bool isLow = true;
          for (int j = 0; j < theirs.GetPointCount(); ++j) {
            const float y = theirs.GetContactPoint(filtered, j).GetY();
            isLow = isLow && !(y > highest);
            if (y > highest) {
              break;
            }
          }
          if (isLow) {
            continue;
          }
          const CVector3f flat(theirs.GetNormal().GetX(), 0.f, theirs.GetNormal().GetZ());
          if (!flat.IsNormalizable() || close_enough(flat, CVector3f::skZeroVector, 0.0001f)) {
            continue;
          }
          const CUnitVector3f normal(flat);
          const CVector3f push = NPhysicsUtils::calculate_surface_momentumless_impulse(normal, stateMomentumless);
          stateMomentumless += push;
          momentumless += push;
          const float friction = NPhysicsUtils::get_surface_friction(state, theirs.GetMaterial(), normal);
          const float restitution = NPhysicsUtils::get_surface_restitution(state, theirs.GetMaterial(), normal);
          const CVector3f surface = NPhysicsUtils::calculate_surface_collision_impulse_with_static(
              normal, velocity, restitution, friction);
          velocity += surface;
          impulse += surface;
        }
      }
    }
    state.AddMomentumlessImpulse(momentumless);
    motion.SetVelocity(motion.GetVelocity() + impulse);
  }
  state.ApplyMotionState(motion);
  state.SetAngularImpulse(CAxisAngle::ZeroRotation());
  state.SetImpulse(CVector3f::skZeroVector);
  return time;
}

// Lets the lower end down as far as a step; without a floor there it falls.
void CPhysicsCapsuleGroundMoverCollider::SnapToGround(const CPhysicsWorld& world, CPhysicsSimulationObject& object,
                                                      const CCapsule& capsule, const CTransform4f& xf,
                                                      const CPhysicsMotionState& motion,
                                                      CCollisionInfoList& list) const {
  CPhysicsState& state = object.SimulationState();
  const float stepDown = GetStepDownHeight(xf.GetTranslation() - state.GetTranslation());
  float distance = stepDown;
  const CTransform4f lower = CTransform4f::Translate(CVector3f::skDownVector * stepDown) * xf;
  CCollisionInfoList found;
  const IPhysicsCollisionResultFilter& resultFilter = *state.GetCollisionResultFilter();
  const CPhysicsMotionState fall =
      make_motion(lower, CVector3f::skDownVector * (stepDown / world.GetScaledTimeStep()));
  CCollidableSphere sphere = make_sphere(object, capsule.GetPointB(), capsule.GetRadius());
  sphere.SetPhysicsObjectId(object.GetId());
  if (NPhysicsSimulationUtils::CheckSweptCollision(world, object.GetNearList(), object, sphere, xf,
                                                   AsUnitVector(CVector3f::skDownVector), found, distance) != 0 &&
      resultFilter.Filter(world, 1, fall, object.GetId(), found, list)) {
    for (const CCollisionImpact& impact : list.GetImpacts()) {
      if (is_on_floor(impact.GetOtherContact(object.GetId()))) {
        CPhysicsMotionState landed = motion;
        landed.SetTranslation(xf.GetTranslation() + CVector3f::skDownVector * (distance - kSkin));
        landed.SetVelocity(CVector3f(landed.GetVelocity().GetX(), 0.f, landed.GetVelocity().GetZ()) *
                           state.GetGroundVelocityDamp());
        state.ApplyMotionState(landed);
        state.SetObjectState(CPhysicsState::kOS_OnGround);
        return;
      }
    }
  }
  state.SetObjectState(CPhysicsState::kOS_OffGround);
  state.ApplyMotionState(motion);
}

void CPhysicsCapsuleGroundMoverCollider::CheckCollisionResults(const CPhysicsWorld& world,
                                                        CPhysicsSimulationObject& object) const {
  CPhysicsState& state = object.SimulationState();
  for (const CCollisionImpact& impact : state.GetLastCollisionInfo().GetImpacts()) {
    const CPhysicsObject* other =
        world.GetPhysicsObjectById(impact.GetOtherContact(object.GetId()).GetPhysicsObjectId());
    if (other != nullptr && other->GetType() != NPhysicsTypes::kOT_Static &&
        other->GetType() != NPhysicsTypes::kOT_Unknown3 &&
        static_cast< const CPhysicsSimulationObject* >(other)->GetSimulationState().CanBeRidden()) {
      state.SetRiderController(other->GetId());
      return;
    }
  }
}

// Feels the way with both ends; steps where neither finds a place to go up or down from.
float CPhysicsCapsuleGroundMoverCollider::MoveAlongGroundSwept(const CPhysicsWorld& world,
                                                               CPhysicsSimulationObject& object,
                                                               const CCapsule& capsule, CCollisionInfoList& list,
                                                               float dt, const CPhysicsMotionState& motion,
                                                               CTransform4f& xf) const {
  CPhysicsState& state = object.SimulationState();
  const IPhysicsCollisionResultFilter& resultFilter = *state.GetCollisionResultFilter();
  const float timeStep = world.GetScaledTimeStep();
  const CTransform4f start = state.GetTransform();
  const CVector3f move = xf.GetTranslation() - start.GetTranslation();
  if (!move.IsNormalizable()) {
    return 0.f;
  }
  const float inverse = ReciprocalEstimateF(timeStep);
  CVector3f direction = move;
  float distance = direction.NormalizeWithMagnitude();
  const float whole = distance;
  {
    const CCollidableSphere sphere = make_sphere(object, capsule.GetPointB(), capsule.GetRadius());
    CCollisionInfoList found;
    CCollisionInfoList filtered;
    bool canMove =
        NPhysicsSimulationUtils::CheckSweptCollision(world, object.GetNearList(), object, sphere, start,
                                                     AsUnitVector(direction), found, distance) != 0 &&
        resultFilter.Filter(world, 0, make_motion(xf, move * inverse), object.GetId(), found, filtered) &&
        CanMoveUpAndDownFromPosition(
            world, object,
            start * CTransform4f::Translate(direction * CMath::FastMax(0.f, distance - kSweepSkin)), &xf);
    if (!canMove) {
      const CCollidableSphere other = make_sphere(object, capsule.GetPointA(), capsule.GetRadius());
      found.Clear();
      filtered.Clear();
      canMove = NPhysicsSimulationUtils::CheckSweptCollision(world, object.GetNearList(), object, other, start,
                                                             AsUnitVector(direction), found, distance) != 0 &&
                resultFilter.Filter(world, 0, make_motion(xf, move * inverse), object.GetId(), found, filtered) &&
                CanMoveUpAndDownFromPosition(
                    world, object,
                    start * CTransform4f::Translate(direction * CMath::FastMax(0.f, distance - kSweepSkin)), &xf);
    }
    if (canMove) {
      NPhysicsUtils::copy_collision_info_list_into(filtered, list);
      CVector3f momentumless = CVector3f::skZeroVector;
      CVector3f impulse = CVector3f::skZeroVector;
      CVector3f stateMomentumless = state.GetMomentumlessImpulse();
      CVector3f velocity = motion.GetVelocity();
      for (const CCollisionInfo& info : filtered.GetInfos()) {
        const int count = info.GetImpactCount();
        for (int i = 0; i < count; ++i) {
          const CCollisionContact& theirs = info.GetImpact(filtered, i).GetOtherContact(object.GetId());
          if (is_on_floor(theirs)) {
            continue;
          }
          const CVector3f push =
              NPhysicsUtils::calculate_surface_momentumless_impulse(theirs.GetNormal(), stateMomentumless);
          momentumless += push;
          stateMomentumless += push;
          const float friction =
              NPhysicsUtils::get_surface_friction(state, theirs.GetMaterial(), theirs.GetNormal());
          const float restitution =
              NPhysicsUtils::get_surface_restitution(state, theirs.GetMaterial(), theirs.GetNormal());
          const CVector3f surface = NPhysicsUtils::calculate_surface_collision_impulse_with_static(
              theirs.GetNormal(), velocity, restitution, friction);
          impulse += surface;
          velocity += surface;
        }
      }
      state.AddMomentumlessImpulse(momentumless);
      CPhysicsMotionState moved = motion;
      moved.SetTranslation(xf.GetTranslation());
      moved.SetVelocity(motion.GetVelocity() + impulse);
      state.ApplyMotionState(moved);
      state.SetAngularImpulse(CAxisAngle::ZeroRotation());
      state.SetImpulse(CVector3f::skZeroVector);
      return distance * dt / whole;
    }
  }
  return MoveAlongGroundStepped(world, object, capsule, list, dt, xf);
}

float CPhysicsCapsuleGroundMoverCollider::GetStepUpHeight(const CVector3f& move) const {
  return CMath::FastMax(CVector2f(move.GetX(), move.GetZ()).Magnitude() * mSlopeUp, mStepUp);
}

bool CPhysicsCapsuleGroundMoverCollider::IsIntractableCollision(const CPhysicsWorld& world,
                                                                const CPhysicsSimulationObject& object,
                                                                const CCollisionInfoList& list, const CVector3f& move,
                                                                CVector3f& along) const {
  const CVector3f flat(move.GetX(), 0.f, move.GetZ());
  CVector3f floor = CVector3f::skZeroVector;
  CVector3f ceiling = CVector3f::skZeroVector;
  bool anyFloor = false;
  bool anyCeiling = false;
  const int count = list.GetImpacts().size();
  if (count >= 2) {
    for (const CCollisionImpact& impact : list.GetImpacts()) {
      const CCollisionContact& theirs = impact.GetOtherContact(object.GetId());
      if (is_on_floor(theirs)) {
        if (CVector3f::Dot(flat, theirs.GetNormal()) < 0.f) {
          anyFloor = true;
          floor = theirs.GetNormal();
        }
      } else if (theirs.GetNormal().GetY() < 0.f && theirs.GetType() != CCollisionContact::kCT_Edge) {
        ceiling = theirs.GetNormal();
        anyCeiling = true;
      }
    }
  } else if (count == 1) {
    // Only one surface yet: feels for the floor with the lower end and for the other with the upper one.
    if (!flat.IsNormalizable()) {
      return false;
    }
    CCollisionInfoList found;
    CCollisionInfoList filtered;
    const CCapsule& capsule = get_capsule(object);
    CVector3f direction = flat;
    const float whole = direction.NormalizeWithMagnitude();
    const bool isUpright = capsule.GetPointA().GetY() < capsule.GetPointB().GetY();
    const CVector3f upperEnd = isUpright ? capsule.GetPointB() : capsule.GetPointA();
    const CVector3f lowerEnd = isUpright ? capsule.GetPointA() : capsule.GetPointB();
    const CPhysicsState& state = object.GetState();
    const CTransform4f xf = CTransform4f::Translate(state.GetTranslation());
    // The game's own: the place for the velocity.
    const CPhysicsMotionState target(state.GetTranslation() + move, state.GetRotation(), state.GetTranslation(),
                                     CAxisAngle::ZeroRotation());
    const IPhysicsCollisionResultFilter& resultFilter = *object.GetSimulationState().GetCollisionResultFilter();
    {
      float distance = whole;
      CCollidableSphere sphere = make_sphere(object, lowerEnd, capsule.GetRadius() + kLargerRadius);
      sphere.SetPhysicsObjectId(object.GetId());
      if (NPhysicsSimulationUtils::CheckSweptCollision(world, object.GetNearList(), object, sphere, xf,
                                                       AsUnitVector(direction), found, distance) == 0 ||
          !resultFilter.Filter(world, 8, target, object.GetId(), found, filtered)) {
        return false;
      }
    }
    for (const CCollisionImpact& impact : filtered.GetImpacts()) {
      const CCollisionContact& theirs = impact.GetOtherContact(object.GetId());
      if (is_on_floor(theirs) && CVector3f::Dot(flat, theirs.GetNormal()) < 0.f) {
        anyFloor = true;
        floor = theirs.GetNormal();
      }
    }
    {
      float distance = whole;
      CCollidableSphere sphere = make_sphere(object, upperEnd, capsule.GetRadius() + kLargerRadius);
      sphere.SetPhysicsObjectId(object.GetId());
      found.Clear();
      filtered.Clear();
      if (NPhysicsSimulationUtils::CheckSweptCollision(world, object.GetNearList(), object, sphere, xf,
                                                       AsUnitVector(direction), found, distance) == 0 ||
          !resultFilter.Filter(world, 8, target, object.GetId(), found, filtered)) {
        return false;
      }
    }
    for (const CCollisionImpact& impact : filtered.GetImpacts()) {
      const CCollisionContact& theirs = impact.GetOtherContact(object.GetId());
      if (!is_on_floor(theirs) && theirs.GetNormal().GetY() < 0.f) {
        ceiling = theirs.GetNormal();
        anyCeiling = true;
      }
    }
  } else {
    return false;
  }
  if (!anyCeiling || !anyFloor) {
    return false;
  }
  CVector3f edge = CVector3f::Cross(floor, ceiling);
  if (!edge.IsNormalizable()) {
    return false;
  }
  edge.Normalize();
  if (CVector3f::Dot(move, edge) < 0.f) {
    edge = -edge;
  }
  along = edge;
  return true;
}

float CPhysicsCapsuleGroundMoverCollider::GetStepDownHeight(const CVector3f& move) const {
  return CMath::FastMax(CVector2f(move.GetX(), move.GetZ()).Magnitude() * mSlopeDown, mStepDown);
}

bool CPhysicsCapsuleGroundMoverCollider::IsOnWall(const CCollisionInfoList& list,
                                                  const CPhysicsSimulationObject& object) const {
  for (const CCollisionInfo& info : list.GetInfos()) {
    const int count = info.GetImpactCount();
    for (int i = 0; i < count; ++i) {
      if (!is_on_floor(info.GetImpact(list, i).GetOtherContact(object.GetId()))) {
        return true;
      }
    }
  }
  return false;
}

void CPhysicsCapsuleGroundMoverCollider::PutTo(COutputStream& out) const {
  kType.PutTo(out);
  out.WriteReal32(mStepUp);
  out.WriteReal32(mStepDown);
  out.WriteReal32(mSlopeUp);
  out.WriteReal32(mSlopeDown);
}
