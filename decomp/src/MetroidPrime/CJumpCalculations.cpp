#include "MetroidPrime/CJumpCalculations.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CGameArchitectureSupport.hpp"

CJumpCalculations::CJumpCalculations(const CJumpParameters& parameters, const CVector3f& from, const CVector3f& to)
: mVelocity(CVector3f::skZeroVector), mGravity(parameters.mGravity), mTimeToApex(0.f), mTimeFromApex(0.f) {
  float fall = 0.f;
  if (parameters.mMethod == CJumpParameters::kM_HeightAndTime) {
    const float time = *parameters.mTime;
    mVelocity.SetX((to.GetX() - from.GetX()) / time);
    mVelocity.SetZ((to.GetZ() - from.GetZ()) / time);
    float height = CMath::FastMax(parameters.mHeight, to.GetY() - from.GetY() + parameters.mHeight);
    float speed = 0.f;
    float twice = 0.f; // the height times the gravity
    if (__builtin_fabsf(height) < 1e-5f) {
      mVelocity.SetY(0.f);
      height = time * time * 0.5f;
      twice = from.GetY() - to.GetY();
    } else {
      float roots[2] = {0.f, 0.f};
      const int count =
          CMath::SolveQuadratic(time * time, time * (height * -4.f), height * -4.f * (from.GetY() - to.GetY()), roots);
      switch (count) {
      case 1:
        speed = roots[0];
        break;
      case 2:
        speed = CMath::FastMax(roots[0], roots[1]);
        break;
      default:
        speed = 1.f;
        break;
      }
      twice = speed * (speed * 0.5f);
      mVelocity.SetY(speed);
    }
    mGravity = twice / height;
    mTimeToApex = speed / mGravity;
    fall = parameters.mHeight + CMath::FastMax(to.GetY(), from.GetY()) - to.GetY();
    mTimeFromApex = CMath::SqrtF((fall + fall) / mGravity);
  } else if (mGravity > 0.f) {
    const float x = to.GetX() - from.GetX();
    const float z = to.GetZ() - from.GetZ();
    const float top = parameters.mHeight + CMath::FastMax(to.GetY(), from.GetY());
    mVelocity.SetY(CMath::SqrtF((mGravity + mGravity) * (top - from.GetY())));
    mTimeToApex = mVelocity.GetY() / mGravity;
    fall = top - to.GetY();
    mTimeFromApex = CMath::SqrtF((fall + fall) / mGravity);
    const float perSecond = FastReciprocalF(mTimeFromApex + mTimeToApex);
    mVelocity.SetX(x * perSecond);
    mVelocity.SetZ(z * perSecond);
  }
  if (parameters.mForDiscreteTimeStep) {
    mVelocity.SetY(AdjustLaunchSpeedForDiscreteTimeStep(mVelocity.GetY(), fall, 0.f, mGravity,
                                                        CGameArchitectureSupport::GetSimulationTimeStep()));
  }
  if (parameters.mMethod == CJumpParameters::kM_Height || parameters.mMethod == CJumpParameters::kM_HeightAndTime) {
    if (!(fall <= 0.f) && mTimeToApex < 0.1f) {
      mTimeFromApex -= 0.1f - mTimeToApex;
      mTimeToApex = 0.1f;
    }
    mTimeFromApex = __builtin_fmaxf(mTimeFromApex, 0.1f);
  }
}

float CJumpCalculations::AdjustLaunchSpeedForDiscreteTimeStep(float speed, float height, float extraTime,
                                                              float gravity, float dt) {
  float best = speed;
  float bestError = 3.4028235e+38f;
  for (int i = 0; i < 20; ++i) {
    float reached;
    float time;
    CalculateMaxHeightAndTimeToApexForDiscreteTimeStep(speed, extraTime, gravity, dt, reached, time);
    const float error = __builtin_fabsf(reached - height);
    if (error < bestError) {
      best = speed;
      bestError = error;
    }
    if (__builtin_fabsf(time) < 1e-5f || error <= 0.0001f) {
      break;
    }
    speed += (reached - height) * -0.5f / time;
  }
  return best;
}

float CJumpCalculations::CalculateVerticalLaunchSpeed(float height, float gravity) {
  const float dt = CGameArchitectureSupport::GetSimulationTimeStep();
  const float speed = CMath::SqrtF((gravity + gravity) * height);
  return speed > 0.f ? AdjustLaunchSpeedForDiscreteTimeStep(speed, height, 0.f, gravity, dt) : speed;
}

float CJumpCalculations::CalculateVerticalLaunchSpeedWithFriction(float height, float gravity, float friction) {
  const float slowing = friction / CGameArchitectureSupport::GetSimulationTimeStep() + gravity;
  const float speed = CalculateVerticalLaunchSpeed(height, slowing);
  return speed > friction ? speed - friction : speed;
}

void CJumpCalculations::CalculateVerticalLaunchSpeedAndGravity(float height, float time, const CVector3f& from,
                                                               const CVector3f& to, float& speed, float& gravity) {
  speed = 0.f;
  const float rise = to.GetY() - from.GetY();
  const float apex = rise < height ? height : rise;
  if (apex < 1.1920929e-07f) {
    speed = 0.f;
    gravity = (from.GetY() - to.GetY()) / (time * 0.5f * time);
    return;
  }
  if (apex > height) {
    speed = (apex + apex) / time;
  } else {
    float roots[2] = {0.f, 0.f};
    const int count =
        CMath::SolveQuadratic(time * -0.25f * time, apex * time, apex * (from.GetY() - to.GetY()), roots);
    speed = count == 2 ? (roots[1] < roots[0] ? roots[0] : roots[1]) : roots[0];
  }
  gravity = speed * (speed * 0.5f) / apex;
}

void CJumpCalculations::CalculateVerticalLaunchSpeedAndHeight(float time, float gravity, const CVector3f& from,
                                                              const CVector3f& to, float& speed, float& height) {
  speed = (gravity * 0.5f * time * time + to.GetY() - from.GetY()) / time;
  height = speed * speed / (gravity + gravity);
}

void CJumpCalculations::CalculateMaxHeightAndTimeToApexForDiscreteTimeStep(float speed, float extraTime, float gravity,
                                                                           float dt, float& height, float& time) {
  const float perStep = gravity * dt;
  const float steps = __builtin_floorf(speed / perStep);
  const float extra = CMath::CeilingF(extraTime / dt) * dt;
  time = steps * dt + extra;
  height = steps * speed * dt + steps * (perStep * -0.5f * dt * (steps + 1.f)) + extra * speed;
}
