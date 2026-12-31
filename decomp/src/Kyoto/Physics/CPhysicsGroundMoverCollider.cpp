#include "Kyoto/Physics/CPhysicsGroundMoverCollider.hpp"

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
#include "Kyoto/Physics/IPhysicsCollisionResultFilter.hpp"
#include "Kyoto/Physics/NPhysicsSimulationUtils.hpp"
#include "Kyoto/Physics/NPhysicsUtils.hpp"

#include <float.h>

static const CFourCC kType('G', 'R', 'N', 'D');

// The names of all these are guesses.
static const float kNothingLeft = 0.00001f; // of the time
static const int kMaxRounds = 4;
static const float kSmallestStep = 0.2f; // of the whole one
static const float kSkin = 0.002f;       // stays this far off the ground
static const float kSameHeight = 0.00001f;
static const float kSameDepth = 0.01f;
static const float kWallPush = 0.15f;
static const uint kSlideBehavior = 1 << 5;

CPhysicsGroundMoverCollider::CPhysicsGroundMoverCollider(float stepUp, float stepDown, float slopeUp, float slopeDown,
                                                         bool e)
: mStepUp(stepUp), mStepDown(stepDown), mSlopeUp(slopeUp), mSlopeDown(slopeDown), x18_(e) {}

CPhysicsGroundMoverCollider::CPhysicsGroundMoverCollider(CInputStream& in)
: mStepUp(in.ReadReal32())
, mStepDown(in.ReadReal32())
, mSlopeUp(in.ReadReal32())
, mSlopeDown(in.ReadReal32())
, x18_(in.ReadBool()) {}

CAABox CPhysicsGroundMoverCollider::PredictMotionBounds(const CPhysicsWorld& world, const CPhysicsState& state,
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

void CPhysicsGroundMoverCollider::MoveObject(const CPhysicsWorld& world, CPhysicsSimulationObject& object) const {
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
  const IPhysicsCollisionResultFilter& resultFilter = *state.GetCollisionResultFilter();
  last.Clear();
  int stuck = 0;
  for (int round = 0; round < kMaxRounds && stuck < 2 && remaining > FLT_EPSILON; ++round) {
    if (round != 0) {
      motion = integrator.PredictMotion(world, state, remaining, extra);
      xf = motion.GetTargetTransform();
    }
    CCollisionInfoList filtered;
    CCollisionInfoList list;
    if (!NPhysicsSimulationUtils::CheckCollision(world, object, xf, list) ||
        !resultFilter.Filter(world, 8, motion, object.GetId(), list, filtered) ||
        CanMoveUpAndDownFromPosition(world, object, filtered, target, &xf)) {
      break;
    }
    filtered.Clear();
    const float time = MoveAlongGround(world, object, filtered, remaining, extra, xf);
    NPhysicsUtils::copy_collision_info_list_into(filtered, last);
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
bool CPhysicsGroundMoverCollider::CanMoveUpAndDownFromPosition(const CPhysicsWorld& world,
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
    if (NCollisionUtils::is_floor(theirs.GetMaterial(), normal)) {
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
      up = bounds.GetMaxPoint().GetY() - otherBottom - kSkin; // the game's own: not down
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

// Halves the way until nothing is in it or the step is small enough, then turns along the wall. Gives the time.
float CPhysicsGroundMoverCollider::MoveAlongGround(const CPhysicsWorld& world, CPhysicsSimulationObject& object,
                                                   CCollisionInfoList& list, float dt,
                                                   IPhysicsMovementIntegrator::EApplyExtraMotion& extra,
                                                   CTransform4f& xf) const {
  CPhysicsState& state = object.SimulationState();
  const IPhysicsMovementIntegrator& integrator = *state.GetMovementIntegrator();
  list.Clear();
  float step = dt * 0.5f;
  float time = step;
  const CPhysicsMotionState half = integrator.PredictMotion(world, state, time, extra);
  CPhysicsMotionState motion = half;
  const float rate = 1.f / dt;
  bool again;
  do {
    if (__builtin_fabsf(step) < kNothingLeft) {
      break;
    }
    const CTransform4f target = motion.GetTargetTransform();
    CCollisionInfoList found;
    const bool free = !NPhysicsSimulationUtils::CheckCollision(world, object, target, found) ||
                      CanMoveUpAndDownFromPosition(world, object, found, target, nullptr);
    if (free || !(step <= dt * kSmallestStep)) {
      time = free ? time + step * 0.5f : time - step * 0.5f;
      step *= 0.5f;
      motion = integrator.PredictMotion(world, state, time, extra);
      again = true;
      continue;
    }

    time -= step;
    motion = integrator.PredictMotion(world, state, time, extra);
    xf = motion.GetTargetTransform();
    for (const CCollisionInfo& info : found.GetInfos()) {
      NPhysicsUtils::copy_collision_info(found, info, list);
    }
    CVector3f momentumless(0.f, 0.f, 0.f);
    CVector3f most(0.f, 0.f, 0.f);
    float closest = FLT_MAX;
    for (const CCollisionInfo& info : found.GetInfos()) {
      const int count = info.GetImpactCount();
      for (int i = 0; i < count; ++i) {
        const CCollisionImpact& impact = info.GetImpact(found, i);
        const CCollisionContact& theirs = impact.GetOtherContact(object.GetId());
        const CCollisionContact& mine = impact.GetContact(object.GetId());
        if (!NCollisionUtils::is_wall(theirs.GetMaterial(), theirs.GetNormal())) {
          continue;
        }
        CUnitVector3f normal = theirs.GetNormal();
        if (NCollisionUtils::is_wall_normal(normal)) {
          normal = CUnitVector3f(CVector3f(normal.GetX(), 0.f, normal.GetZ()).AsNormalizedOrZero());
        }
        const float friction = NPhysicsUtils::get_surface_friction(state, theirs.GetMaterial(), normal);
        const float restitution = NPhysicsUtils::get_surface_restitution(state, theirs.GetMaterial(), normal);
        const CVector3f impulse = NPhysicsUtils::calculate_surface_collision_impulse_with_static(
            normal, half.GetVelocity(), restitution, friction);
        if (mine.GetDepth() < closest ||
            (__builtin_fabsf(mine.GetDepth() - closest) < kSameDepth &&
             CVector3f::Dot(impulse, state.GetVelocity()) > CVector3f::Dot(most, state.GetVelocity()))) {
          momentumless =
              NPhysicsUtils::calculate_surface_momentumless_impulse(normal, state.GetMomentumlessImpulse()) +
              normal * state.GetMass() * rate * kWallPush;
          const bool alike = close_enough(impulse, CVector3f::skZeroVector, 0.0001f) ||
                             __builtin_fabsf(mine.GetDepth() - closest) < kSameDepth;
          if (!alike || CVector3f::Dot(impulse, state.GetVelocity()) > CVector3f::Dot(most, state.GetVelocity())) {
            most = impulse;
          }
          closest = CMath::FastMin(closest, mine.GetDepth());
        }
      }
    }
    state.AddMomentumlessImpulse(momentumless);
    motion.SetVelocity(motion.GetVelocity() + most);
    again = false;
  } while (again);
  state.ApplyMotionState(motion);
  state.SetAngularImpulse(CAxisAngle::ZeroRotation());
  state.SetImpulse(CVector3f::skZeroVector);
  extra = IPhysicsMovementIntegrator::kAEM_No;
  return time;
}

// Onto the floor below, if it isn't too far down or up; it falls otherwise.
void CPhysicsGroundMoverCollider::SnapToGround(const CPhysicsWorld& world, CPhysicsSimulationObject& object,
                                               const CTransform4f& xf, const CPhysicsMotionState& motion,
                                               CCollisionInfoList& list) const {
  CPhysicsState& state = object.SimulationState();
  const CVector3f move = xf.GetTranslation() - state.GetTranslation();
  const float stepDown = GetStepDownHeight(move);
  const CTransform4f lower = CTransform4f::Translate(CVector3f::skDownVector * stepDown) * xf;
  CCollisionInfoList found;
  const IPhysicsCollisionResultFilter& resultFilter = *state.GetCollisionResultFilter();
  const CPhysicsMotionState fall(lower.GetTranslation(), CQuaternion::FromMatrix(lower),
                                 CVector3f::skDownVector * ((stepDown + kSkin) / world.GetScaledTimeStep()),
                                 CAxisAngle::ZeroRotation());
  if (NPhysicsSimulationUtils::CheckCollision(world, object, lower, found) &&
      resultFilter.Filter(world, 1, fall, object.GetId(), found, list)) {
    float top = -FLT_MAX;
    bool onFloor = false;
    for (const CCollisionImpact& impact : list.GetImpacts()) {
      const CCollisionContact& theirs = impact.GetOtherContact(object.GetId());
      if (__builtin_fabsf(__builtin_fabsf(theirs.GetNormal().GetX()) - 1.f) < kSameHeight &&
          __builtin_fabsf(theirs.GetDepth()) < kSameHeight) {
        continue; // only slides along it
      }
      if (NCollisionUtils::is_floor(theirs.GetMaterial(), theirs.GetNormal())) {
        for (int i = 0; i < theirs.GetPointCount(); ++i) {
          const float y = theirs.GetContactPoint(list, i).GetY() + kSameHeight + kSkin;
          if (y > top) {
            top = y;
            onFloor = true;
          }
        }
      } else {
        for (int i = 0; i < theirs.GetPointCount(); ++i) {
          const float y = theirs.GetContactPoint(list, i).GetY();
          if (y > top && !x18_) {
            top = y;
            onFloor = false;
          }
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
        return;
      }
      bool slides = true;
      for (const CCollisionImpact& impact : list.GetImpacts()) {
        const CCollisionContact& theirs = impact.GetOtherContact(object.GetId());
        slides &= (theirs.GetMaterial().GetBehaviors() & kSlideBehavior) != 0;
      }
      if (!slides) {
        return;
      }
      state.SetObjectState(CPhysicsState::kOS_OffGround);
      list.Clear();
      state.ApplyMotionState(motion);
      return;
    }
  }
  state.SetObjectState(CPhysicsState::kOS_OffGround);
  state.ApplyMotionState(motion);
}

// Rides on the first thing it touches that can be ridden.
void CPhysicsGroundMoverCollider::CheckCollisionResults(const CPhysicsWorld& world,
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

float CPhysicsGroundMoverCollider::GetStepUpHeight(const CVector3f& move) const {
  return CMath::FastMax(CVector2f(move.GetX(), move.GetZ()).Magnitude() * mSlopeUp, mStepUp);
}

float CPhysicsGroundMoverCollider::GetStepDownHeight(const CVector3f& move) const {
  return CMath::FastMax(CVector2f(move.GetX(), move.GetZ()).Magnitude() * mSlopeDown, mStepDown);
}

// Whether what is right below isn't a floor, with what it is if the list has nothing yet.
bool CPhysicsGroundMoverCollider::IsOnWallAtPosition(const CPhysicsWorld& world, const CPhysicsSimulationObject& object,
                                                     const CTransform4f& xf, CCollisionInfoList& list) const {
  const CPhysicsState& state = object.GetSimulationState();
  const float stepDown = GetStepDownHeight(xf.GetTranslation() - state.GetTranslation());
  const CTransform4f lower = CTransform4f::Translate(CVector3f::skDownVector * stepDown) * xf;
  CCollisionInfoList found;
  CCollisionInfoList filtered;
  const IPhysicsCollisionResultFilter& resultFilter = *state.GetCollisionResultFilter();
  const CPhysicsMotionState fall(lower.GetTranslation(), CQuaternion::FromMatrix(lower),
                                 CVector3f::skDownVector * ((stepDown + kSkin) / world.GetScaledTimeStep()),
                                 CAxisAngle::ZeroRotation());
  if (!NPhysicsSimulationUtils::CheckCollision(world, object, lower, found) ||
      !resultFilter.Filter(world, 1, fall, object.GetId(), found, filtered)) {
    return false;
  }
  float top = -FLT_MAX;
  bool onFloor = false;
  for (const CCollisionImpact& impact : filtered.GetImpacts()) {
    const CCollisionContact& theirs = impact.GetOtherContact(object.GetId());
    if (__builtin_fabsf(__builtin_fabsf(theirs.GetNormal().GetX()) - 1.f) < kSameHeight &&
        __builtin_fabsf(theirs.GetDepth()) < kSameHeight) {
      continue;
    }
    if (NCollisionUtils::is_floor(theirs.GetMaterial(), theirs.GetNormal())) {
      for (int i = 0; i < theirs.GetPointCount(); ++i) {
        const float y = theirs.GetContactPoint(filtered, i).GetY() + kSameHeight + kSkin;
        if (y > top) {
          top = y;
          onFloor = true;
        }
      }
    } else {
      for (int i = 0; i < theirs.GetPointCount(); ++i) {
        const float y = theirs.GetContactPoint(filtered, i).GetY();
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
    for (const CCollisionInfo& info : filtered.GetInfos()) {
      NPhysicsUtils::copy_collision_info(filtered, info, list);
    }
  }
  return true;
}

void CPhysicsGroundMoverCollider::PutTo(COutputStream& out) const {
  kType.PutTo(out);
  out.WriteReal32(mStepUp);
  out.WriteReal32(mStepDown);
  out.WriteReal32(mSlopeUp);
  out.WriteReal32(mSlopeDown);
  out.WriteBool(x18_);
}
