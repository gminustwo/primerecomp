#include "MetroidPrime/Cameras/NCameraTarget.hpp"

#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/NPhysicsUtils.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "MetroidPrime/Components/IPhysicsGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLookAtOffset.hpp"

static const float kDegreesPerRadian = 57.295776f;

inline NCameraTarget::CTargetMotion::STurnHistory::STurnHistory()
: mWeights{5.f, 3.f, 3.f, 1.f, 1.f} {}

NCameraTarget::CTargetMotion::CTargetMotion(const CTransform4f& xf)
: mPosition(xf.GetTranslation())
, mDisplacement(CVector3f::skZeroVector)
, mVelocity(CVector3f::skZeroVector)
, mPlatformDisplacement(CVector3f::skZeroVector)
, mOwnDisplacement(CVector3f::skZeroVector)
, mOwnVelocity(CVector3f::skZeroVector)
, mSurfaceDisplacement(CVector3f::skZeroVector)
, mMovementHeading(xf.GetColumn(2))
, mGroundHeight(xf.GetTranslation().GetY())
, mLowestHeight(xf.GetTranslation().GetY())
, mGroundHeightChange(xf.GetTranslation().GetY())
, mOnGround(true)
, mDirection(xf.GetColumn(2))
, mOwnDirection(xf.GetColumn(2))
, mLateralDirection(xf.GetColumn(2))
, mOwnLateralDirection(xf.GetColumn(2))
, mLastDirection(xf.GetColumn(2))
, mOwnLastDirection(xf.GetColumn(2))
, mLastLateralDirection(xf.GetColumn(2))
, mOwnLastLateralDirection(xf.GetColumn(2))
, mSpeed(0.f)
, mOwnSpeed(0.f)
, mLateralSpeed(0.f)
, mOwnLateralSpeed(0.f)
, mTurn(0.f)
, mLateralTurn(0.f)
, mOwnTurn(0.f)
, mOwnLateralTurn(0.f)
, mLateralDistance(0.f)
, mOwnLateralDistance(0.f) {}

// What one velocity says about the target's direction, in space and on the ground.
inline void NCameraTarget::CTargetMotion::UpdateDirection(
    const CVector3f& velocity, float dt, const CVector3f& last, CVector3f& direction, CVector3f& lateralDirection,
    CVector3f& lastDirection, CVector3f& lastLateralDirection, float& speed, float& lateralSpeed,
    float& turn, float& lateralTurn, float& lateralDistance) {
  if (!velocity.IsNormalizable() || close_enough(velocity, CVector3f::skZeroVector, 0.0001f)) {
    direction = CVector3f::skZeroVector;
    lateralDirection = CVector3f::skZeroVector;
    speed = 0.f;
    lateralSpeed = 0.f;
    turn = 0.f;
    lateralTurn = 0.f;
    lateralDistance = 0.f;
    return;
  }

  const CVector3f previous = direction;
  direction = velocity;
  speed = direction.NormalizeWithMagnitude();
  lastDirection = last;
  turn = previous.IsNormalizable()
             ? CVector3f::GetAngleDiff(direction, previous) * kDegreesPerRadian
             : 0.f;

  const CVector3f previousLateral = lastLateralDirection;
  lateralDirection = velocity;
  lateralDirection.SetY(0.f);
  if (lateralDirection.IsNormalizable()) {
    lateralSpeed = lateralDirection.NormalizeWithMagnitude();
    lateralDistance = lateralSpeed * dt;
    lastLateralDirection = lateralDirection;
    const float side = previousLateral.GetZ() * lastLateralDirection.GetX() -
                       previousLateral.GetX() * lastLateralDirection.GetZ();
    const float sign = side < 0.f ? -kDegreesPerRadian : kDegreesPerRadian;
    lateralTurn = CVector3f::GetAngleDiff(lastLateralDirection, previousLateral) * sign;
  } else {
    lateralDirection = CVector3f::skZeroVector;
    lateralSpeed = 0.f;
    lateralDistance = 0.f;
    lateralTurn = 0.f;
  }
}

void NCameraTarget::CTargetMotion::Update(const ICameraTargetGOC& target, const CStateManager& mgr,
                                          float dt) {
  if (dt <= 0.f) {
    return;
  }
  const CTransform4f& xf = target.GetTransform(mgr);
  const CVector3f up = xf.GetColumn(1);
  const CVector3f position = xf.GetTranslation();
  const CVector3f displacement =
      target.ShouldResetPreviousPosition() ? CVector3f::skZeroVector : position - mPosition;
  const float rate = 1.f / dt;
  mDisplacement = displacement;
  mVelocity = displacement * rate;

  mPlatformDisplacement = CVector3f::skZeroVector;
  if (const IPhysicsGOC* physics = target.GetPhysicsGOC(mgr)) {
    if (const CPhysicsObject* object = physics->GetPhysicsObject(mgr)) {
      mPlatformDisplacement =
          NPhysicsUtils::get_rider_controller_offset(*mgr.PhysicsWorld(), object->GetState());
    }
  }

  UpdateDirection(mVelocity, dt, mDirection, mDirection, mLateralDirection, mLastDirection,
                  mLastLateralDirection, mSpeed, mLateralSpeed, mTurn, mLateralTurn,
                  mLateralDistance);
  mOwnTurnHistory.mTurns.push_front(mTurn);
  mLateralTurnHistory.mTurns.push_front(mLateralTurn);

  mOwnDisplacement = mDisplacement - mPlatformDisplacement;
  mSurfaceDisplacement =
      target.WasMovementInputDriven(mgr)
          ? mOwnDisplacement - up * CVector3f::Dot(up, mOwnDisplacement)
          : CVector3f::skZeroVector;
  mMovementHeading = mSurfaceDisplacement.IsNormalizable() ? mSurfaceDisplacement.AsNormalized()
                                                          : mMovementHeading;
  mOwnVelocity = mOwnDisplacement * rate;

  // the game keeps the last direction of the other kind here, too
  UpdateDirection(mOwnVelocity, dt, mLastDirection, mOwnDirection, mOwnLateralDirection, mOwnLastDirection,
                  mOwnLastLateralDirection, mOwnSpeed, mOwnLateralSpeed, mOwnTurn, mOwnLateralTurn,
                  mOwnLateralDistance);
  mOwnTurnHistory.mTurns.push_front(mOwnTurn);
  mOwnLateralTurnHistory.mTurns.push_front(mOwnLateralTurn);

  mPosition = position;
  mOnGround = false;
  mGroundHeightChange = 0.f;
  float height = 0.f;
  if (target.IsConsideredOnGround(mgr, height)) {
    mOnGround = true;
    mGroundHeightChange = height - mGroundHeight - mPlatformDisplacement.GetY();
    mGroundHeight = height;
    mLowestHeight = height;
  } else {
    mLowestHeight = CMath::FastMin(mLowestHeight, mPosition.GetY());
  }
}

CVector3f NCameraTarget::get_target_look_at(CStateManager& mgr, const CGameCamera& camera,
                                            TUniqueId id, ELookAtType type) {
  const ICameraTargetGOC* target =
      ICameraTargetGOC::CastInterface(mgr.GetObjectManager().GetComponentById(id));
  if (target == nullptr) {
    return CVector3f::skZeroVector;
  }
  switch (type) {
  case kLAT_Position:
    return target->GetLookAtPosition(mgr, camera);
  case kLAT_PositionWithFlags:
    return target->GetLookAtPositionWithFlags(mgr, ICameraTargetGOC::TLookAtPositionFlags(1));
  case kLAT_BoundsCenter: {
    const rstl::optional_object< CAABox > bounds = target->GetBounds(mgr);
    if (bounds.valid()) {
      return bounds->GetCenterPoint();
    }
    return target->GetTransform(mgr).GetTranslation();
  }
  case kLAT_Orbit: {
    const rstl::optional_object< CVector3f > orbit = target->GetOrbitLookAtPosition(mgr);
    if (orbit.valid()) {
      return *orbit;
    }
    return target->GetLookAtPosition(mgr, camera);
  }
  case kLAT_HalfwayToOrbit: {
    const CVector3f position = target->GetLookAtPosition(mgr, camera);
    const rstl::optional_object< CVector3f > orbit = target->GetOrbitLookAtPosition(mgr);
    if (orbit.valid()) {
      return position + (*orbit - position) * 0.5f;
    }
    return position;
  }
  case kLAT_EntityOrigin:
    return target->GetLookAtPositionWithFlags(mgr, ICameraTargetGOC::TLookAtPositionFlags(2));
  default:
    return target->GetTransform(mgr).GetTranslation();
  }
}

CVector3f NCameraTarget::get_look_at_offset_at_speed(const SLdrLookAtOffset& offset, float speed) {
  const float side = offset.mSideSpline.EvaluateAt(speed, nullptr);
  const float forward = offset.mForwardSpline.EvaluateAt(speed, nullptr);
  const float up = offset.mUpSpline.EvaluateAt(speed, nullptr);
  return CVector3f(side, up, forward);
}

inline float NCameraTarget::CTargetMotion::STurnHistory::GetWeightedAverage() const {
  if (mTurns.empty()) {
    return 0.f;
  }
  const long count = mTurns.end() - mTurns.begin();
  float sum = 0.f;
  const float* weight = mWeights;
  for (rstl::reserved_circular_buffer< float, 5 >::const_iterator it = mTurns.begin();
       it != mTurns.end(); ++it) {
    sum += *it * *weight++;
  }
  float total = mWeights[0];
  for (long i = 1; i != count; ++i) {
    total += mWeights[i];
  }
  return sum * FastReciprocalF(total);
}

float NCameraTarget::CTargetMotion::GetWeightedLateralAngularVelocity(
    EIncludePlatformMotion platform) const {
  return platform == kIPM_Yes ? mLateralTurnHistory.GetWeightedAverage()
                              : mOwnLateralTurnHistory.GetWeightedAverage();
}

float NCameraTarget::CTargetMotion::GetWeightedAngularVelocity(
    EIncludePlatformMotion platform) const {
  return platform == kIPM_Yes ? mTurnHistory.GetWeightedAverage()
                              : mOwnTurnHistory.GetWeightedAverage();
}
