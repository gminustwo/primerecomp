#include "Kyoto/Math/CHPBController.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "libm.h"

static const float kPi = 3.1415927f;
static const float kTwoPi = 6.2831855f;
static const float kMaxSine = 0.99999976f;

CHPBController::CHPBController(const CTransform4f& xf, CPIDController::EPIDType type, float proportional,
                               float integral, float derivative)
: mAngles(GetHPB(xf)), mVelocity(0.f, 0.f, 0.f), mController(mAngles, type, proportional, integral, derivative) {}

CVector3f CHPBController::GetHPB(const CTransform4f& xf) const {
  const float pitch = float(asin(double(CMath::Clamp(-kMaxSine, xf.Get(1, 1), kMaxSine))));
  const float heading = float(atan2(double(xf.Get(1, 0)), double(xf.Get(1, 2))));
  const float bank = float(atan2(double(xf.Get(0, 1)), double(xf.Get(2, 1))));
  return CVector3f(heading, pitch, bank);
}

CTransform4f CHPBController::GetTransform(const CVector3f& angles) const {
  const float sinHeading = CMath::FastSinR(angles.GetX());
  const float cosHeading = CMath::FastCosR(angles.GetX());
  const float sinPitch = CMath::FastSinR(angles.GetY());
  const float cosPitch = CMath::FastCosR(angles.GetY());
  const float sinBank = CMath::FastSinR(angles.GetZ());
  const float cosBank = CMath::FastCosR(angles.GetZ());
  return CTransform4f::FromColumns(CVector3f(sinHeading * sinPitch * sinBank + cosHeading * cosBank,
                                             cosPitch * -sinHeading,
                                             sinHeading * sinPitch * cosBank - cosHeading * sinBank),
                                   CVector3f(sinHeading * cosBank - cosHeading * sinPitch * sinBank,
                                             cosHeading * cosPitch,
                                             sinBank * -sinHeading - cosHeading * sinPitch * cosBank),
                                   CVector3f(cosPitch * sinBank, sinPitch, cosPitch * cosBank),
                                   CVector3f::skZeroVector);
}

float CHPBController::GetShorterTarget(float target, float current) const {
  const float distance = __builtin_fabsf(target - current);
  const float higher = target + kTwoPi;
  if (__builtin_fabsf(higher - current) < distance) {
    return higher;
  }
  const float lower = target - kTwoPi;
  if (__builtin_fabsf(lower - current) < distance) {
    return lower;
  }
  return target;
}

float CHPBController::GetClampedOffset(float angle) const {
  if (angle > kPi) {
    return -kTwoPi;
  }
  if (angle < -kPi) {
    return kTwoPi;
  }
  return 0.f;
}

void CHPBController::Update(const CTransform4f&, const CTransform4f& target, float dt) {
  const CVector3f current = mAngles;
  CVector3f angles = GetHPB(target);
  angles.SetX(GetShorterTarget(angles.GetX(), current.GetX()));
  angles.SetZ(GetShorterTarget(angles.GetZ(), current.GetZ()));
  mController.Update(angles, current, dt);
  mVelocity += mController.GetThrust() * dt;
  mAngles = current + mVelocity * dt;
  CVector3f delta(0.f, 0.f, 0.f);
  delta.SetX(GetClampedOffset(mAngles.GetX()));
  mAngles.SetX(mAngles.GetX() + delta.GetX());
  delta.SetZ(GetClampedOffset(mAngles.GetZ()));
  mAngles.SetZ(mAngles.GetZ() + delta.GetZ());
  mController.Localize(delta);
}
