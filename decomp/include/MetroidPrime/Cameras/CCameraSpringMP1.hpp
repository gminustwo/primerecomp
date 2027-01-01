#pragma once

#include "Kyoto/Math/CMath.hpp"
#include "types.h"

// Pulls a number toward a target. The names are the GameCube game's.
class CCameraSpringMP1 {
public:
  inline CCameraSpringMP1(float k, float max, float tardis)
  : mK(k), mK2Sqrt(CMath::SqrtF(k) * 2.f), mMax(max), mTardis(tardis), mDx(0.f) {}

  float ApplyDistanceSpring(float target, float current, float dt);
  float ApplyDistanceSpringNoMax(float target, float current, float dt);
  void Reset();

private:
  float mK;
  float mK2Sqrt;
  float mMax;
  float mTardis;
  float mDx; // how fast it changes
};
CHECK_SIZEOF(CCameraSpringMP1, 0x14);
