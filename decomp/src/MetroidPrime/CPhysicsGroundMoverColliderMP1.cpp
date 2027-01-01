#include "MetroidPrime/CPhysicsGroundMoverColliderMP1.hpp"

#include "Collision/CCollisionInfoList.hpp"
#include "Collision/NCollisionUtils.hpp"
#include "Kyoto/CFourCC.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Physics/CPhysicsCollisionFailsafe.hpp"
#include "Kyoto/Physics/CPhysicsMotionState.hpp"
#include "Kyoto/Physics/CPhysicsSimulationObject.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/Physics/NPhysicsSimulationUtils.hpp"
#include "Kyoto/Physics/NPhysicsUtils.hpp"
#include "rstl/optional_object.hpp"

#include <float.h>

static const CFourCC kType('G', 'R', 'N', 'D');

// The names of all these are guesses.
static const float kNothingLeft = 0.00001f; // of the time
static const int kMaxRounds = 5;
static const int kMaxStuck = 4;
static const float kSmallestStep = 0.2f; // of the whole one
static const float kSkin = 0.002f;       // stays this far off the ground
static const float kSameHeight = 0.00001f;
static const float kSameDepth = 0.00001f;
static const float kWallPush = 0.15f;
static const uint kNoFloorBehavior = 1 << 8;
static const float kCeilingNormal = -0.996f;

CPhysicsGroundMoverColliderMP1::CPhysicsGroundMoverColliderMP1(float stepUp, float stepDown, float slopeUp, float slopeDown)
: mStepUp(stepUp), mStepDown(stepDown), mSlopeUp(slopeUp), mSlopeDown(slopeDown) {}

CPhysicsGroundMoverColliderMP1::CPhysicsGroundMoverColliderMP1(CInputStream& in)
: mStepUp(in.ReadReal32())
, mStepDown(in.ReadReal32())
, mSlopeUp(in.ReadReal32())
, mSlopeDown(in.ReadReal32()) {}

CAABox CPhysicsGroundMoverColliderMP1::PredictMotionBounds(const CPhysicsWorld& world, const CPhysicsState& state,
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
  bounds = bounds.MakePaddedAABox(CVector3f(0.5f, 0.5f, 0.5f));
  return bounds;
}

void CPhysicsGroundMoverColliderMP1::MoveObject(const CPhysicsWorld& world, CPhysicsSimulationObject& object) const {
  CPhysicsState& state = object.SimulationState();
  const IPhysicsMovementIntegrator& integrator = *state.GetMovementIntegrator();
  integrator.PreApplyForces(world, state, world.GetScaledTimeStep());
  float remaining = world.GetScaledTimeStep();
  IPhysicsMovementIntegrator::EApplyExtraMotion extra = IPhysicsMovementIntegrator::kAEM_Yes;
  const CPhysicsMotionState whole = integrator.PredictMotion(world, state, remaining, extra);
  CPhysicsMotionState motion = whole;
  const CTransform4f target = whole.GetTargetTransform();
  CTransform4f xf = target;
  CCollisionInfoList& last = state.WorkingLastCollisionInfo();
  last.Clear();
  int stuck = 0;
  for (int round = 0; round < kMaxRounds && stuck < kMaxStuck && remaining > FLT_EPSILON; ++round) {
    if (round != 0) {
      motion = integrator.PredictMotion(world, state, remaining, extra);
      xf = motion.GetTargetTransform();
    }
    CCollisionInfoList list;
    if (!NPhysicsSimulationUtils::CheckCollision(world, object, xf, list) ||
        CanMoveUpAndDownFromPosition(world, object, list, target, &xf)) {
      break;
    }
    list.Clear();
    const float time = MoveAlongGround(world, object, list, remaining, extra, xf);
    NPhysicsUtils::copy_collision_info_list_into(list, last);
    remaining -= time;
    if (__builtin_fabsf(time) < kNothingLeft) {
      ++stuck;
    }
  }

  CTransform4f safe = CTransform4f::skIdentity;
  if (CPhysicsCollisionFailsafe::DoCollisionFailsafe(world, object, xf, safe)) {
    xf = safe;
    motion.SetTranslation(safe.GetTranslation());
  }
  if (last.GetInfos().empty()) {
    SnapToGround(world, object, xf, motion, last);
  } else {
    CCollisionInfoList list;
    SnapToGround(world, object, xf, motion, list);
    NPhysicsUtils::copy_collision_info_list_into(list, last);
  }
  state.LastCollisionInfo();
  integrator.PostApplyForces(world, state, world.GetScaledTimeStep());
  CheckCollisionResults(world, object);
}

// Whether there is room when it steps onto the floors it touches, or down from what is above.
bool CPhysicsGroundMoverColliderMP1::CanMoveUpAndDownFromPosition(const CPhysicsWorld& world,
                                                               const CPhysicsSimulationObject& object,
                                                               const CCollisionInfoList& list, const CTransform4f& xf,
                                                               CTransform4f* out) const {
  const CAABox bounds = object.GetState().GetCollisionObject()->GetTransformedAABox(xf);
  float floorTop = -FLT_MAX;
  float otherTop = -FLT_MAX;
  float otherBottom = FLT_MAX;
  bool anyOther = false;
  for (const CCollisionImpact& impact : list.GetImpacts()) {
    const CCollisionContact& theirs = impact.GetOtherContact(object.GetId());
    const CUnitVector3f normal = theirs.GetNormal();
    rstl::optional_object< CVector3f > otherNormal;
    if (theirs.HasX38()) {
      otherNormal = theirs.GetX38();
    }
    const bool isFloor = NCollisionUtils::is_floor(theirs.GetMaterial(), normal);
    const bool isOtherFloor =
        otherNormal.valid() && NCollisionUtils::is_floor(theirs.GetMaterial(), AsUnitVector(*otherNormal));
    if (isFloor || isOtherFloor) {
      for (int i = 0; i < theirs.GetPointCount(); ++i) {
        floorTop = CMath::FastMax(theirs.GetContactPoint(list, i).GetY(), floorTop);
      }
    } else {
      for (int i = 0; i < theirs.GetPointCount(); ++i) {
        const float y = theirs.GetContactPoint(list, i).GetY();
        otherTop = CMath::FastMax(y, otherTop);
        otherBottom = CMath::FastMin(y, otherBottom);
      }
      anyOther = true;
    }
  }

  float up;
  if (anyOther) {
    const CVector3f move = xf.GetTranslation() - object.GetState().GetTranslation();
    const float stepUp = GetStepUpHeight(move);
    const float stepDown = GetStepDownHeight(move);
    if (otherBottom < bounds.GetMaxPoint().GetY() && otherBottom + stepDown > bounds.GetMaxPoint().GetY()) {
      up = otherBottom - bounds.GetMaxPoint().GetY() - kSkin;
    } else {
      const bool canStep = otherTop < floorTop + kSameHeight && floorTop > bounds.GetMinPoint().GetY() &&
                           floorTop - stepUp < bounds.GetMinPoint().GetY();
      if (!canStep) {
        return false;
      }
      up = floorTop - bounds.GetMinPoint().GetY() + kSkin;
    }
  } else {
    const CVector3f move = xf.GetTranslation() - object.GetState().GetTranslation();
    up = CMath::FastMin(GetStepUpHeight(move), floorTop - bounds.GetMinPoint().GetY() + kSkin);
  }
  const CTransform4f moved = CTransform4f::Translate(CVector3f::skUpVector * up) * xf;
  if (NPhysicsSimulationUtils::CheckCollision_Boolean_NoPostFilter(world, object, moved)) {
    return false;
  }
  if (out != nullptr) {
    *out = moved;
  }
  return true;
}

// The normal of the surface itself, not of the edge or point, where the contact has one.
static inline CUnitVector3f get_surface_normal(const CCollisionContact& contact) {
  CVector3f normal = contact.GetNormal();
  if (contact.HasX38()) {
    normal = contact.GetX38();
  }
  return AsUnitVector(normal);
}

// Looks for the last place it can get to, then turns along the wall. Gives the time.
float CPhysicsGroundMoverColliderMP1::MoveAlongGround(const CPhysicsWorld& world, CPhysicsSimulationObject& object,
                                                      CCollisionInfoList& list, float dt,
                                                      IPhysicsMovementIntegrator::EApplyExtraMotion& extra,
                                                      CTransform4f& xf) const {
  CPhysicsState& state = object.SimulationState();
  const IPhysicsMovementIntegrator& integrator = *state.GetMovementIntegrator();
  float step = dt * 0.5f;
  float time = step;
  const CPhysicsMotionState half = integrator.PredictMotion(world, state, time, extra);
  CPhysicsMotionState motion = half;
  CPhysicsMotionState touching = half;
  CPhysicsMotionState free = integrator.PredictMotion(world, state, 0.f, extra);
  float freeTime = 0.f;
  bool anyFree = false;
  list.Clear();
  CCollisionInfoList found;
  while (step > dt * kSmallestStep) {
    motion = integrator.PredictMotion(world, state, time, extra);
    const CTransform4f target = motion.GetTargetTransform();
    found.Clear();
    const bool blocked = (NPhysicsSimulationUtils::CheckCollision(world, object, target, found) &&
                          !CanMoveUpAndDownFromPosition(world, object, found, target, nullptr)) ||
                         IsOnWallAtPosition(world, object, target, found);
    step *= 0.5f;
    if (blocked) {
      touching = motion;
      time -= step;
    } else {
      free = motion;
      time += step;
      freeTime = time;
      anyFree = true;
    }
  }

  found.Clear();
  if (NPhysicsSimulationUtils::CheckCollision(world, object, touching.GetTargetTransform(), found)) {
    motion = free;
    xf = motion.GetTargetTransform();
    NPhysicsUtils::copy_collision_info_list_into(found, list);
    CVector3f momentumless(0.f, 0.f, 0.f);
    CVector3f most(0.f, 0.f, 0.f);
    float closest = FLT_MAX;
    bool anyWall = false;
    for (const CCollisionInfo& info : found.GetInfos()) {
      const int count = info.GetImpactCount();
      for (int i = 0; i < count; ++i) {
        const CCollisionImpact& impact = info.GetImpact(found, i);
        const CCollisionContact& theirs = impact.GetOtherContact(object.GetId());
        const CCollisionContact& mine = impact.GetContact(object.GetId());
        CUnitVector3f normal = get_surface_normal(theirs);
        if (!NCollisionUtils::is_wall(theirs.GetMaterial(), normal) &&
            !(normal.GetY() > kCeilingNormal && normal.GetY() < 0.f)) {
          continue;
        }
        CVector3f flat = normal;
        if (normal.GetY() > 0.f) {
          flat = CVector3f(normal.GetX(), 0.f, normal.GetZ()).AsNormalizedOrZero();
        }
        if (!flat.IsNormalizable()) {
          continue;
        }
        normal = CUnitVector3f(flat);
        momentumless = NPhysicsUtils::calculate_surface_momentumless_impulse(normal, state.GetMomentumlessImpulse()) +
                       normal * state.GetMass() * kWallPush;
        const float friction = NPhysicsUtils::get_surface_friction(state, theirs.GetMaterial(), normal);
        const float restitution = NPhysicsUtils::get_surface_restitution(state, theirs.GetMaterial(), normal);
        const CVector3f impulse = NPhysicsUtils::calculate_surface_collision_impulse_with_static(
            normal, half.GetVelocity(), restitution, friction);
        const bool alike = close_enough(impulse, CVector3f::skZeroVector, 0.0001f) ||
                           __builtin_fabsf(mine.GetDepth() - closest) < kSameDepth;
        if (!alike || impulse.MagSquared() > most.MagSquared()) {
          most = impulse;
        }
        closest = mine.GetDepth() < closest ? mine.GetDepth() : closest;
        anyWall = true;
      }
    }
    if (!anyWall) {
      for (const CCollisionImpact& impact : found.GetImpacts()) {
        const CCollisionContact& theirs = impact.GetOtherContact(object.GetId());
        const CUnitVector3f normal = get_surface_normal(theirs);
        if (NCollisionUtils::is_floor(theirs.GetMaterial(), normal)) {
          momentumless =
              NPhysicsUtils::calculate_surface_momentumless_impulse(normal, state.GetMomentumlessImpulse()) +
              normal * state.GetMass() * 0.f;
          const float friction = NPhysicsUtils::get_surface_friction(state, theirs.GetMaterial(), normal);
          const float restitution = NPhysicsUtils::get_surface_restitution(state, theirs.GetMaterial(), normal);
          most = NPhysicsUtils::calculate_surface_collision_impulse_with_static(normal, half.GetVelocity(),
                                                                                restitution, friction);
          break;
        }
      }
    }
    state.AddMomentumlessImpulse(momentumless);
    motion.SetVelocity(motion.GetVelocity() + most);
  } else {
    motion = touching;
  }
  if (!anyFree) {
    motion.SetTranslation(state.GetTranslation());
    freeTime = 0.f;
  }
  state.ApplyMotionState(motion);
  state.SetAngularImpulse(CAxisAngle::ZeroRotation());
  state.SetImpulse(CVector3f::skZeroVector);
  extra = IPhysicsMovementIntegrator::kAEM_No;
  return freeTime;
}

static inline CTransform4f get_lower(const CTransform4f& xf, float distance) {
  return CTransform4f::Translate(CVector3f::skDownVector * distance) * xf;
}

static inline float get_floor_margin() { return 2.f * kSkin + kSameHeight; }

// Onto the floor below, if it isn't too far down or up; it falls otherwise.
void CPhysicsGroundMoverColliderMP1::SnapToGround(const CPhysicsWorld& world, CPhysicsSimulationObject& object,
                                                  const CTransform4f& xf, const CPhysicsMotionState& motion,
                                                  CCollisionInfoList& list) const {
  CPhysicsState& state = object.SimulationState();
  const CVector3f move = xf.GetTranslation() - state.GetTranslation();
  float touching = GetStepDownHeight(move);
  CTransform4f lower = get_lower(xf, touching);
  if (NPhysicsSimulationUtils::CheckCollision_Boolean_NoPostFilter(world, object, lower)) {
    // Closer to where it starts to touch something.
    float step = touching * 0.5f;
    float distance = touching - step;
    for (int i = 0; i < 3; ++i) {
      lower = get_lower(xf, distance);
      if (NPhysicsSimulationUtils::CheckCollision_Boolean_NoPostFilter(world, object, lower)) {
        touching = distance;
        distance += step * -0.5f;
      } else {
        distance += step * 0.5f;
      }
      step *= 0.5f;
    }
    lower = get_lower(xf, touching);
    NPhysicsSimulationUtils::CheckCollision(world, object, lower, list);
    float highest = -FLT_MAX;
    float top = -FLT_MAX;
    bool onFloor = false;
    for (const CCollisionImpact& impact : list.GetImpacts()) {
      const CCollisionContact& theirs = impact.GetOtherContact(object.GetId());
      if (__builtin_fabsf(theirs.GetNormal().GetY()) < kSameHeight &&
          __builtin_fabsf(theirs.GetDepth()) < kSameHeight) {
        continue; // only slides along it
      }
      CUnitVector3f normal = theirs.GetNormal();
      if (!NCollisionUtils::is_floor(theirs.GetMaterial(), normal) && theirs.HasX38()) {
        normal = AsUnitVector(theirs.GetX38());
      }
      const bool isFloor = NCollisionUtils::is_floor(theirs.GetMaterial(), normal);
      const bool noFloor = (theirs.GetMaterial().GetBehaviors() & kNoFloorBehavior) != 0;
      for (int i = 0; i < theirs.GetPointCount(); ++i) {
        const float y = theirs.GetContactPoint(list, i).GetY();
        static const float skFloorMargin = get_floor_margin();
        const float height = isFloor ? y + skFloorMargin : y;
        if (height > highest) {
          highest = height;
          top = y + kSkin;
          onFloor = isFloor ? onFloor || !noFloor : onFloor && noFloor;
        }
      }
    }
    if (onFloor) {
      const CAABox bounds = object.GetState().GetCollisionObject()->GetTransformedAABox(xf);
      const float up = top - bounds.GetMinPoint().GetY();
      if (up < GetStepUpHeight(move)) {
        CPhysicsMotionState landed = motion;
        landed.SetTranslation(xf.GetTranslation() + CVector3f::skUpVector * up);
        landed.SetVelocity(CVector3f(landed.GetVelocity().GetX() * state.GetGroundVelocityDamp(), 0.f,
                                     landed.GetVelocity().GetZ() * state.GetGroundVelocityDamp()));
        state.ApplyMotionState(landed);
        state.SetObjectState(CPhysicsState::kOS_OnGround);
      }
      return;
    }
  }
  state.SetObjectState(CPhysicsState::kOS_OffGround);
  state.ApplyMotionState(motion);
}

// Rides on the first thing it touches that can be ridden.
void CPhysicsGroundMoverColliderMP1::CheckCollisionResults(const CPhysicsWorld& world,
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

float CPhysicsGroundMoverColliderMP1::GetStepUpHeight(const CVector3f& move) const {
  return CMath::FastMax(CVector2f(move.GetX(), move.GetZ()).Magnitude() * mSlopeUp, mStepUp);
}

float CPhysicsGroundMoverColliderMP1::GetStepDownHeight(const CVector3f& move) const {
  return CMath::FastMax(CVector2f(move.GetX(), move.GetZ()).Magnitude() * mSlopeDown, mStepDown);
}

// Whether what is right below isn't a floor, with what it is if the list has nothing yet.
bool CPhysicsGroundMoverColliderMP1::IsOnWallAtPosition(const CPhysicsWorld& world, const CPhysicsSimulationObject& object,
                                                     const CTransform4f& xf, CCollisionInfoList& list) const {
  const CPhysicsState& state = object.GetSimulationState();
  const float stepDown = GetStepDownHeight(xf.GetTranslation() - state.GetTranslation());
  const CTransform4f lower = CTransform4f::Translate(CVector3f::skDownVector * stepDown) * xf;
  CCollisionInfoList found;
  if (!NPhysicsSimulationUtils::CheckCollision(world, object, lower, found)) {
    return false;
  }
  float top = -FLT_MAX;
  bool onFloor = false;
  for (const CCollisionImpact& impact : found.GetImpacts()) {
    const CCollisionContact& theirs = impact.GetOtherContact(object.GetId());
    if (__builtin_fabsf(__builtin_fabsf(theirs.GetNormal().GetX()) - 1.f) < kSameHeight &&
        __builtin_fabsf(theirs.GetDepth()) < kSameHeight) {
      continue;
    }
    if (NCollisionUtils::is_floor(theirs.GetMaterial(), theirs.GetNormal())) {
      for (int i = 0; i < theirs.GetPointCount(); ++i) {
        const float y = theirs.GetContactPoint(found, i).GetY() + kSameHeight + kSkin;
        if (y > top) {
          top = y;
          onFloor = true;
        }
      }
    } else {
      for (int i = 0; i < theirs.GetPointCount(); ++i) {
        const float y = theirs.GetContactPoint(found, i).GetY();
        if (y > top) {
          top = y;
          onFloor = false;
        }
      }
    }
  }
  if (onFloor) {
    return false;
  }
  if (list.GetInfos().empty()) {
    for (const CCollisionInfo& info : found.GetInfos()) {
      NPhysicsUtils::copy_collision_info(found, info, list);
    }
  }
  return true;
}

void CPhysicsGroundMoverColliderMP1::PutTo(COutputStream& out) const {
  kType.PutTo(out);
  out.WriteReal32(mStepUp);
  out.WriteReal32(mStepDown);
  out.WriteReal32(mSlopeUp);
  out.WriteReal32(mSlopeDown);
}
