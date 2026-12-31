#include "Kyoto/Input/CNXSixAxisAnalysis.hpp"

#include "Kyoto/Math/CMath.hpp"

#include "libm.h"

static const float skOverPi = 1.f / 3.1415927f;
static const CVector3f skStraightAhead(0.f, 0.f, 1.f);

CVector3f CNXSixAxisAnalysis::sBeatStart(1.f, 1.f, 1.f);
CVector3f CNXSixAxisAnalysis::sBeatHold(0.5f, 0.5f, 0.5f);

void CNXSixAxisAnalysis::SetBeatAccelerationThresholds(const CVector3f& start, const CVector3f& hold) {
  sBeatStart = start;
  sBeatHold = hold;
}

void CNXSixAxisAnalysis::Update(const nn::hid::SixAxisSensorState& left, const nn::hid::SixAxisSensorState& right,
                                float dt) {
  mVirtualButtons = 0;
  UpdateMotion(left, dt, mLeftAngularVelocity, mLeftDown, mLeftRestingAcceleration, mLeftAcceleration, mLeftTiltY,
               mLeftTiltX);
  UpdateMotion(right, dt, mRightAngularVelocity, mRightDown, mRightRestingAcceleration, mRightAcceleration, mRightTiltY,
               mRightTiltX);
  UpdateCursor(left, mResetLeftCursor, mLeftCursor, mLeftCursorVelocity, mLeftCursorCenter, mLeftCursorPitch);
  UpdateCursor(right, mResetRightCursor, mRightCursor, mRightCursorVelocity, mRightCursorCenter, mRightCursorPitch);

  UpdateBeatDetection(mBeatZ.mLeft, mLeftAcceleration.GetZ(), kVB_LeftBeatBack, dt, sBeatStart.GetZ(), sBeatHold.GetZ());
  UpdateBeatDetection(mBeatZ.mRight, mRightAcceleration.GetZ(), kVB_RightBeatBack, dt, sBeatStart.GetZ(),
                      sBeatHold.GetZ());
  UpdateBeatDetection(mBeatZ.mLeftBack, -mLeftAcceleration.GetZ(), kVB_LeftBeatForward, dt, sBeatStart.GetZ(),
                      sBeatHold.GetZ());
  UpdateBeatDetection(mBeatZ.mRightBack, -mRightAcceleration.GetZ(), kVB_RightBeatForward, dt, sBeatStart.GetZ(),
                      sBeatHold.GetZ());
  UpdateBeatDetection(mBeatX.mLeft, mLeftAcceleration.GetX(), kVB_LeftBeatRight, dt, sBeatStart.GetX(), sBeatHold.GetX());
  UpdateBeatDetection(mBeatX.mRight, mRightAcceleration.GetX(), kVB_RightBeatRight, dt, sBeatStart.GetX(),
                      sBeatHold.GetX());
  UpdateBeatDetection(mBeatX.mLeftBack, -mLeftAcceleration.GetX(), kVB_LeftBeatLeft, dt, sBeatStart.GetX(),
                      sBeatHold.GetX());
  UpdateBeatDetection(mBeatX.mRightBack, -mRightAcceleration.GetX(), kVB_RightBeatLeft, dt, sBeatStart.GetX(),
                      sBeatHold.GetX());
  UpdateBeatDetection(mBeatY.mLeft, mLeftAcceleration.GetY(), kVB_LeftBeatUp, dt, sBeatStart.GetY(), sBeatHold.GetY());
  UpdateBeatDetection(mBeatY.mRight, mRightAcceleration.GetY(), kVB_RightBeatUp, dt, sBeatStart.GetY(),
                      sBeatHold.GetY());
  UpdateBeatDetection(mBeatY.mLeftBack, -mLeftAcceleration.GetY(), kVB_LeftBeatDown, dt, sBeatStart.GetY(),
                      sBeatHold.GetY());
  UpdateBeatDetection(mBeatY.mRightBack, -mRightAcceleration.GetY(), kVB_RightBeatDown, dt, sBeatStart.GetY(),
                      sBeatHold.GetY());

  UpdateShakeDetection(mLeftShake, mLeftAcceleration, kVB_LeftShake, dt, 0.06f, 1.5f, 0.3f);
  UpdateShakeDetection(mRightShake, mRightAcceleration, kVB_RightShake, dt, 0.06f, 1.5f, 0.3f);
}

// Part of the way to where gravity says the half is tilted, the short way around.
static inline void TiltToward(float& tilt, float target, float amount) {
  const float distance = target - tilt;
  float nearest = distance < -1.f ? target + 2.f : target;
  if (distance > 1.f) {
    nearest = target - 2.f;
  }
  tilt += amount * (nearest - tilt);
  if (tilt > 1.f) {
    tilt -= 2.f;
  } else if (tilt < -1.f) {
    tilt += 2.f;
  }
}

void CNXSixAxisAnalysis::UpdateMotion(const nn::hid::SixAxisSensorState& state, float dt, CVector3f& angularVelocity,
                                      CVector3f& down, float& restingAcceleration, CVector3f& acceleration, float& tiltY,
                                      float& tiltX) {
  angularVelocity = CVector3f(state.angularVelocity.x, state.angularVelocity.y, state.angularVelocity.z);
  acceleration = CVector3f(state.acceleration.x, state.acceleration.y, state.acceleration.z);
  const float magnitude = acceleration.Magnitude();
  if (angularVelocity.MagSquared() < 0.001f * 0.001f) {
    restingAcceleration += (1.f - powf(1.f - 0.99f, dt / (1.f / 60.f))) * (magnitude - restingAcceleration);
  }

  // The less gravity alone pulls, and the more it pulls along the axis, the less it says.
  const float trust = CMath::FastMax(0.f, 1.f - __builtin_fabsf(magnitude - restingAcceleration));
  const float trustX = trust * CMath::Clamp(0.f, 0.1f - __builtin_fabsf(acceleration.GetX()) * 0.3f, 0.1f);
  const float trustY = trust * CMath::Clamp(0.f, 0.1f - __builtin_fabsf(acceleration.GetY()) * 0.3f, 0.1f);
  tiltY += angularVelocity.GetX() * 4.f * dt;
  tiltX -= angularVelocity.GetY() * 4.f * dt;
  TiltToward(tiltY, float(atan2(-acceleration.GetY(), -acceleration.GetZ())) * skOverPi, trustX);
  TiltToward(tiltX, float(atan2(-acceleration.GetX(), -acceleration.GetZ())) * skOverPi, trustY);

  down = CVector3f(-state.direction.x.z, -state.direction.y.z, -state.direction.z.z);
}

void CNXSixAxisAnalysis::UpdateCursor(const nn::hid::SixAxisSensorState& state, bool& reset, CVector2f& cursor,
                                      CVector2f& velocity, CVector3f& center, float& pitch) {
  const CVector2f last = cursor;
  if (state.attributes.Test(nn::hid::SixAxisSensorAttributeBit_IsConnected)) {
    const float y = (float(acos(state.direction.y.z)) - pitch) * -2.f * skOverPi;
    const CVector3f ahead = CVector3f(-state.direction.y.x, 0.f, state.direction.y.y).AsNormalizedOrZero();
    const float angle = float(acos(CMath::Clamp(-1.f, CVector3f::Dot(ahead, center), 1.f)));
    const float side = CVector3f::Dot(ahead, CVector3f::Cross(center, CVector3f(0.f, 1.f, 0.f)));
    cursor = CVector2f(CMath::FastFSel(side, angle, -angle) * 2.f * skOverPi, y);
  } else {
    cursor = CVector2f::skZeroVector;
  }
  velocity = 16.f * CVector2f(cursor.GetX() - last.GetX(), cursor.GetY() - last.GetY());

  if (reset) {
    center = CVector3f(-state.direction.y.x, 0.f, state.direction.y.y);
    if (center.IsNormalizable()) {
      center.Normalize();
    } else {
      center = skStraightAhead;
    }
    pitch = float(acos(state.direction.y.z));
    cursor = CVector2f::skZeroVector;
    reset = false;
  }
}

void CNXSixAxisAnalysis::UpdateBeatDetection(float& timer, float acceleration, EVirtualButtons button, float dt,
                                             float start, float hold) {
  if (timer <= 0.f) {
    if (acceleration > start) {
      timer = dt;
    }
  } else if (acceleration < hold) {
    timer = 0.f;
    return;
  } else {
    timer += dt;
  }
  if (timer > 0.f) {
    mVirtualButtons |= button;
  }
}

void CNXSixAxisAnalysis::UpdateShakeDetection(float& timer, const CVector3f& acceleration, EVirtualButtons button,
                                              float dt, float duration, float start, float hold) {
  const float magnitude = acceleration.MagSquared();
  if (timer <= 0.f) {
    if (magnitude > start * start) {
      timer = 1.1920929e-07f;
    }
  } else if (magnitude < hold * hold) {
    timer += dt;
    if (timer >= duration) {
      timer = 0.f;
      return;
    }
  } else {
    timer = 1.1920929e-07f;
  }
  if (timer > 0.f) {
    mVirtualButtons |= button;
  }
}

void CNXSixAxisAnalysis::ResetLeftCursor() { mResetLeftCursor = true; }

void CNXSixAxisAnalysis::ResetRightCursor() { mResetRightCursor = true; }
