#include "MetroidPrime/Cameras/CCameraSpringMP1.hpp"

float CCameraSpringMP1::ApplyDistanceSpring(float target, float current, float dt) {
  const float acceleration = (target - current) * mK - mK2Sqrt * mDx;
  float result = mDx * dt * mTardis + current;
  mDx += mTardis * (acceleration * dt);
  if (result < target) {
    result = target;
  }
  if (result - target > mMax) {
    result = mMax + target;
  }
  return result;
}

float CCameraSpringMP1::ApplyDistanceSpringNoMax(float target, float current, float dt) {
  const float acceleration = (target - current) * mK - mK2Sqrt * mDx;
  const float result = mDx * dt * mTardis + current;
  mDx += mTardis * (acceleration * dt);
  return result < target ? target : result;
}

void CCameraSpringMP1::Reset() {
  mK2Sqrt = CMath::SqrtF(mK) * 2.f;
  mDx = 0.f;
}
