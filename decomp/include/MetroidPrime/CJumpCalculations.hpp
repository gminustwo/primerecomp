#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

// How to jump somewhere. The names of the fields and the enum's values are guesses.
class CJumpParameters {
public:
  enum EMethod { kM_Default = 1, kM_Height, kM_HeightAndTime };

  inline CJumpParameters()
  : mHeight(3.f), mGravity(9.81f), mTime(0.f), mForDiscreteTimeStep(false), mMethod(kM_Default) {
    mTime.clear(); // the game's is 0 as well
  }
  // With that gravity, as long as it takes.
  inline CJumpParameters(float height, float gravity)
  : mHeight(height), mGravity(gravity), mForDiscreteTimeStep(false), mMethod(kM_Height) {}
  // With the gravity that takes that long.
  inline CJumpParameters(float height, float gravity, float time)
  : mHeight(height), mGravity(gravity), mTime(time), mForDiscreteTimeStep(false), mMethod(kM_HeightAndTime) {}

  float mHeight; // above the higher end
  float mGravity;
  rstl::optional_object< float > mTime;
  bool mForDiscreteTimeStep : 1;
  EMethod mMethod;
};
CHECK_SIZEOF(CJumpParameters, 0x18);

// The jump itself. The names of the fields are guesses.
class CJumpCalculations {
public:
  CJumpCalculations(const CJumpParameters& parameters, const CVector3f& from, const CVector3f& to);

  // The speed that comes closest to that height when the jump moves in whole steps.
  static float AdjustLaunchSpeedForDiscreteTimeStep(float speed, float height, float extraTime, float gravity, float dt);
  static float CalculateVerticalLaunchSpeed(float height, float gravity);
  static float CalculateVerticalLaunchSpeedWithFriction(float height, float gravity, float friction);
  static void CalculateVerticalLaunchSpeedAndGravity(float height, float time, const CVector3f& from,
                                                     const CVector3f& to, float& speed, float& gravity);
  static void CalculateVerticalLaunchSpeedAndHeight(float time, float gravity, const CVector3f& from,
                                                    const CVector3f& to, float& speed, float& height);
  static void CalculateMaxHeightAndTimeToApexForDiscreteTimeStep(float speed, float extraTime, float gravity, float dt,
                                                                 float& height, float& time);

  CVector3f mVelocity;
  float mGravity;
  float mTimeToApex;
  float mTimeFromApex;
};
CHECK_SIZEOF(CJumpCalculations, 0x18);
