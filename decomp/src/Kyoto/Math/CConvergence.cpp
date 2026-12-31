#include "Kyoto/Math/CConvergence.hpp"

#include "Kyoto/Math/CMath.hpp"

CConvergence::CConvergence(float initial, float target, EConvergenceType type)
: mInitialValue(initial), mValue(initial), mTarget(target), mType(type) {}

CConvergence::~CConvergence() {}

void CConvergence::Reset() { mValue = mInitialValue; }

void CConvergence::ResetFrom(const CConvergence* other) {
  mValue = other->mValue;
  mTarget = other->mTarget;
}

float CConvergence::GetValue() const { return mValue; }

float CConvergence::GetTarget() const { return mTarget; }

float CConvergence::GetVelocity() const { return 0.f; }

void CConvergence::ResetToValue(float value) {
  mValue = value;
  mTarget = value;
}

CSpringConvergence::CSpringConvergence(float initial, float target, float springConstant, float timeScale,
                                       float maxDistance, EWobblePrevention wobblePrevention)
: CConvergence(initial, target, kCT_Spring)
, mSpringConstant(springConstant)
, mDampingConstant(CalculateCriticalDampingConstant(springConstant))
, mTimeScale(timeScale)
, mVelocity(0.f)
, mMaxDistance(maxDistance)
, mWobblePrevention(wobblePrevention) {}

float CSpringConvergence::CalculateCriticalDampingConstant(float springConstant) {
  return CMath::SqrtF(springConstant) * 2.f;
}

CSpringConvergence::CSpringConvergence(float initial, float target, float springConstant, float dampingConstant,
                                       float timeScale, float maxDistance, EWobblePrevention wobblePrevention)
: CConvergence(initial, target, kCT_Spring)
, mSpringConstant(springConstant)
, mDampingConstant(dampingConstant)
, mTimeScale(timeScale)
, mVelocity(0.f)
, mMaxDistance(maxDistance)
, mWobblePrevention(wobblePrevention) {}

void CSpringConvergence::Reset() {
  CConvergence::Reset();
  mVelocity = 0.f;
}

void CSpringConvergence::ResetFrom(const CConvergence* other) {
  CConvergence::ResetFrom(other);
  if (other != nullptr && other->GetType() == kCT_Spring) {
    mVelocity = static_cast< const CSpringConvergence* >(other)->mVelocity;
  }
}

float CSpringConvergence::Update(float dt) {
  const float distance = mTarget - mValue;
  const float acceleration = mSpringConstant * distance - mDampingConstant * mVelocity;
  const float oldVelocity = mVelocity;
  const float step = mTimeScale * dt;
  const float velocity = oldVelocity + acceleration * step;
  const float move = step * velocity;
  mVelocity = velocity;
  if (mWobblePrevention != kWP_No) {
    // Only ever toward the target, and not beyond it.
    mValue += CMath::FastFSel(distance, CMath::FastFSel(move, move, 0.f), CMath::FastFSel(move, 0.f, move));
    if ((distance < 0.f && mValue < mTarget) || (distance > 0.f && mTarget < mValue)) {
      const float slower =
          CMath::FastFSel(__builtin_fabsf(velocity) - __builtin_fabsf(oldVelocity), oldVelocity, velocity);
      mValue = mTarget;
      mVelocity = CMath::FastFSel(__builtin_fabsf(slower) - 0.01f, slower, 0.f);
    } else if (__builtin_fabsf(distance) < 1e-5f) {
      mVelocity = 0.f;
    }
  } else {
    mValue += move;
  }
  mValue = CMath::Clamp(mTarget - mMaxDistance, mValue, mTarget + mMaxDistance);
  return mValue;
}

void CSpringConvergence::ResetToValue(float value) {
  CConvergence::ResetToValue(value);
  mVelocity = 0.f;
}

CPIDConvergence::CPIDConvergence(float initial, float target, uint type, float proportional, float integral,
                                 float derivative, float tolerance)
: CConvergence(initial, target, kCT_PID)
, mController(0.f, CPIDController::EPIDType(type), proportional, integral, derivative)
, mVelocity(0.f)
, mTolerance(tolerance) {}

void CPIDConvergence::Reset() {
  CConvergence::Reset();
  mVelocity = 0.f;
  mController.ResetToValue(GetValue());
}

void CPIDConvergence::ResetFrom(const CConvergence* other) {
  CConvergence::ResetFrom(other);
  if (other != nullptr && other->GetType() == kCT_PID) {
    mVelocity = static_cast< const CPIDConvergence* >(other)->mVelocity;
  }
}

float CPIDConvergence::Update(float dt) {
  const float target = GetTarget();
  mController.Update(target, GetValue(), dt);
  mVelocity += mController.GetOutput() * dt;
  const float newTarget = GetTarget();
  float value;
  if (__builtin_fabsf(newTarget - GetValue()) < mTolerance) {
    mController.ResetToValue(GetTarget());
    value = GetTarget();
  } else {
    value = GetValue() + mVelocity * dt;
  }
  SetValue(value);
  return GetValue();
}

void CPIDConvergence::ResetToValue(float value) {
  CConvergence::ResetToValue(value);
  mVelocity = 0.f;
  mController.ResetToValue(GetValue());
}

CVelocityConvergence::CVelocityConvergence(float initial, float target, float acceleration, float maxVelocity,
                                           float maxDistance)
: CConvergence(initial, target, kCT_Velocity)
, mMaxVelocity(maxVelocity)
, mVelocity(0.f)
, mAcceleration(acceleration)
, mMaxDistance(maxDistance) {}

void CVelocityConvergence::Reset() {
  CConvergence::Reset();
  mVelocity = 0.f;
}

void CVelocityConvergence::ResetFrom(const CConvergence* other) {
  CConvergence::ResetFrom(other);
  if (other != nullptr && other->GetType() == kCT_Velocity) {
    mVelocity = static_cast< const CVelocityConvergence* >(other)->mVelocity;
  }
}

float CVelocityConvergence::Update(float dt) {
  const float target = GetTarget();
  const float value = GetValue();
  float change = 0.f;
  if (!(__builtin_fabsf(target - value) < 1e-5f)) {
    change = CMath::FastFSel(target - value, mAcceleration, -mAcceleration) * dt;
  }
  mVelocity = change + mVelocity;
  if (!(__builtin_fabsf(mMaxVelocity) < 1e-5f)) {
    mVelocity = CMath::Clamp(-mMaxVelocity, mVelocity, mMaxVelocity);
  }
  float newValue = GetValue() + mVelocity * dt;
  newValue = CMath::Clamp(mTarget - mMaxDistance, newValue, mTarget + mMaxDistance);
  const float oldValue = GetValue();
  SetValue(newValue);
  const float before = mTarget - oldValue;
  const float after = mTarget - GetValue();
  if ((before < 0.f && after > 0.f) || (before > 0.f && after < 0.f)) {
    SetValue(mTarget);
    mVelocity = 0.f;
  }
  return GetValue();
}

void CVelocityConvergence::ResetToValue(float value) {
  CConvergence::ResetToValue(value);
  mVelocity = 0.f;
}

CInstantConvergence::CInstantConvergence(float value) : CConvergence(value, value, kCT_Instant) {}

float CInstantConvergence::Update(float dt) {
  mValue = mTarget;
  return mValue;
}

CProportionalConvergence::CProportionalConvergence(float initial, float target, float speed, const CMayaSpline& spline)
: CConvergence(initial, target, kCT_Proportional), mSpline(spline), mSpeed(speed) {}

float CProportionalConvergence::Update(float dt) {
  const float distance = mTarget - mValue;
  const float speed = mSpline.EvaluateAt(__builtin_fabsf(distance), nullptr);
  if (distance > 0.f) {
    const float value = mValue + speed * mSpeed * dt;
    mValue = value < mTarget ? value : mTarget;
  } else if (distance < 0.f) {
    const float value = mValue - speed * mSpeed * dt;
    mValue = mTarget < value ? value : mTarget;
  } else {
    mValue = mTarget;
  }
  return mValue;
}
