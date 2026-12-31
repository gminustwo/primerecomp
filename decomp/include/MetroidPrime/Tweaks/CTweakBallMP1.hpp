#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/TOneStatic.hpp"
#include "MetroidPrime/Tweaks/ITweakObjectMP1.hpp"

struct SLdrTwk_Ball_MP1Typedef;

class CTweakBallMP1 : public ITweakObjectMP1, public TOneStatic< CTweakBallMP1 > {
public:
  CTweakBallMP1(const SLdrTwk_Ball_MP1Typedef& from);

  inline float GetMaxBallTranslationAcceleration(int s) const {
    return mMaxTranslationAcceleration[s];
  }
  inline float GetBallTranslationFriction(int s) const { return mTranslationFriction[s]; }
  inline float GetBallTranslationMaxSpeed(int s) const { return mTranslationMaxSpeed[s]; }
  inline float GetBallCameraAnglePerSecond() const { return mBallCameraAnglePerSecond; }
  inline const CVector3f& GetBallCameraOffset() const { return mBallCameraOffset; }
  inline float GetBallCameraMinSpeedDistance() const { return mBallCameraMinSpeedDistance; }
  inline float GetBallCameraMaxSpeedDistance() const { return mBallCameraMaxSpeedDistance; }
  inline float GetBallCameraBackwardsDistance() const { return mBallCameraBackwardsDistance; }
  inline float GetBallCameraSpringConstant() const { return mBallCameraSpringConstant; }
  inline float GetBallCameraSpringMax() const { return mBallCameraSpringMax; }
  inline float GetBallCameraSpringTardis() const { return mBallCameraSpringTardis; }
  inline float GetBallCameraCentroidSpringConstant() const {
    return mBallCameraCentroidSpringConstant;
  }
  inline float GetBallCameraCentroidSpringMax() const { return mBallCameraCentroidSpringMax; }
  inline float GetBallCameraCentroidSpringTardis() const { return mBallCameraCentroidSpringTardis; }
  inline float GetBallCameraCentroidDistanceSpringConstant() const {
    return mBallCameraCentroidDistanceSpringConstant;
  }
  inline float GetBallCameraCentroidDistanceSpringMax() const {
    return mBallCameraCentroidDistanceSpringMax;
  }
  inline float GetBallCameraCentroidDistanceSpringTardis() const {
    return mBallCameraCentroidDistanceSpringTardis;
  }
  inline float GetBallCameraLookAtSpringConstant() const { return mBallCameraLookAtSpringConstant; }
  inline float GetBallCameraLookAtSpringMax() const { return mBallCameraLookAtSpringMax; }
  inline float GetBallCameraLookAtSpringTardis() const { return mBallCameraLookAtSpringTardis; }
  inline float GetBallForwardBrakingAcceleration(int s) const {
    return mBallForwardBrakingAcceleration[s];
  }
  inline float GetBallGravity() const { return mBallGravity; }
  inline float GetBallWaterGravity() const { return mBallWaterGravity; }
  inline float GetBallSlipFactor(int s) const { return mBallSlipFactor[s]; }
  inline float GetConservativeDoorCameraDistance() const { return mConservativeDoorCamDistance; }
  inline float GetBallCameraChaseElevation() const { return mBallCameraChaseElevation; }
  inline float GetBallCameraChaseDampenAngle() const { return mBallCameraChaseDampenAngle; }
  inline float GetBallCameraChaseDistance() const { return mBallCameraChaseDistance; }
  inline float GetBallCameraChaseYawSpeed() const { return mBallCameraChaseYawSpeed; }
  inline float GetBallCameraChaseAnglePerSecond() const { return mBallCameraChaseAnglePerSecond; }
  inline const CVector3f& GetBallCameraChaseLookAtOffset() const {
    return mBallCameraChaseLookAtOffset;
  }
  inline float GetBallCameraChaseSpringConstant() const { return mBallCameraChaseSpringConstant; }
  inline float GetBallCameraChaseSpringMax() const { return mBallCameraChaseSpringMax; }
  inline float GetBallCameraChaseSpringTardis() const { return mBallCameraChaseSpringTardis; }
  inline float GetBallCameraBoostElevation() const { return mBallCameraBoostElevation; }
  inline float GetBallCameraBoostDampenAngle() const { return mBallCameraBoostDampenAngle; }
  inline float GetBallCameraBoostDistance() const { return mBallCameraBoostDistance; }
  inline float GetBallCameraBoostYawSpeed() const { return mBallCameraBoostYawSpeed; }
  inline float GetBallCameraBoostAnglePerSecond() const { return mBallCameraBoostAnglePerSecond; }
  inline const CVector3f& GetBallCameraBoostLookAtOffset() const {
    return mBallCameraBoostLookAtOffset;
  }
  inline float GetBallCameraBoostSpringConstant() const { return mBallCameraBoostSpringConstant; }
  inline float GetBallCameraBoostSpringMax() const { return mBallCameraBoostSpringMax; }
  inline float GetBallCameraBoostSpringTardis() const { return mBallCameraBoostSpringTardis; }
  inline float GetBallCameraControlDistance() const { return mBallCameraControlDistance; }
  inline float GetMinimumAlignmentSpeed() const { return mMinimumAlignmentSpeed; }
  inline float GetTireness() const { return mTireness; }
  inline float GetMaxLeanAngle() const { return mMaxLeanAngle; }
  inline float GetTireToMarbleThresholdSpeed() const { return mTireToMarbleThresholdSpeed; }
  inline float GetMarbleToTireThresholdSpeed() const { return mMarbleToTireThresholdSpeed; }
  inline float GetForceToLeanGain() const { return mForceToLeanGain; }
  inline float GetLeanTrackingGain() const { return mLeanTrackingGain; }
  inline float GetLeftStickDivisor() const { return mLeftStickDivisor; }
  inline float GetRightStickDivisor() const { return mRightStickDivisor; }
  inline float GetBallTouchRadius() const { return mBallTouchRadius; }
  inline float GetBoostBallChargeTime0() const { return mBoostBallChargeTime0; }
  inline float GetBoostBallIncrementalSpeed0() const { return mBoostBallIncrementalSpeed0; }
  inline float GetBoostBallChargeTime1() const { return mBoostBallChargeTime1; }
  inline float GetBoostBallIncrementalSpeed1() const { return mBoostBallIncrementalSpeed1; }
  inline float GetBoostBallChargeTime2() const { return mBoostBallChargeTime2; }
  inline float GetBoostBallIncrementalSpeed2() const { return mBoostBallIncrementalSpeed2; }
  inline float GetBoostBallDrainTime() const { return mBoostBallDrainTime; }
  inline float GetBoostBallMaxChargeTime() const { return mBoostBallMaxChargeTime; }
  inline float GetBoostBallMinChargeTime() const { return mBoostBallMinChargeTime; }
  inline float GetBoostBallMinRelativeSpeedForDamage() const {
    return mBoostBallMinRelativeSpeedForDamage;
  }

private:
  float mMaxTranslationAcceleration[8];
  float mTranslationFriction[8];
  float mTranslationMaxSpeed[8];
  float x68_;
  float x6c_;
  float x70_;
  float x74_;
  float mBallCameraAnglePerSecond;
  CVector3f mBallCameraOffset;
  float mBallCameraMinSpeedDistance;
  float mBallCameraMaxSpeedDistance;
  float mBallCameraBackwardsDistance;
  float x94_;
  float mBallCameraSpringConstant;
  float mBallCameraSpringMax;
  float mBallCameraSpringTardis;
  float mBallCameraCentroidSpringConstant;
  float mBallCameraCentroidSpringMax;
  float mBallCameraCentroidSpringTardis;
  float mBallCameraCentroidDistanceSpringConstant;
  float mBallCameraCentroidDistanceSpringMax;
  float mBallCameraCentroidDistanceSpringTardis;
  float mBallCameraLookAtSpringConstant;
  float mBallCameraLookAtSpringMax;
  float mBallCameraLookAtSpringTardis;
  float mBallForwardBrakingAcceleration[8];
  float mBallGravity;
  float mBallWaterGravity;
  float xf0_;
  float xf4_;
  float xf8_;
  float xfc_;
  float x100_;
  float x104_;
  float x108_;
  float x10c_;
  float x110_;
  float x114_;
  float x118_;
  float x11c_;
  float x120_;
  float x124_;
  float x128_;
  float x12c_;
  float mBallSlipFactor[8];
  float x150_;
  float x154_;
  float x158_;
  float x15c_;
  float x160_;
  float x164_;
  float x168_;
  float x16c_;
  float x170_;
  float mConservativeDoorCamDistance;
  float x178_;
  float mBallCameraChaseElevation;
  float mBallCameraChaseDampenAngle;
  float mBallCameraChaseDistance;
  float mBallCameraChaseYawSpeed;
  float mBallCameraChaseAnglePerSecond;
  CVector3f mBallCameraChaseLookAtOffset;
  float mBallCameraChaseSpringConstant;
  float mBallCameraChaseSpringMax;
  float mBallCameraChaseSpringTardis;
  float mBallCameraBoostElevation;
  float mBallCameraBoostDampenAngle;
  float mBallCameraBoostDistance;
  float mBallCameraBoostYawSpeed;
  float mBallCameraBoostAnglePerSecond;
  CVector3f mBallCameraBoostLookAtOffset;
  float mBallCameraBoostSpringConstant;
  float mBallCameraBoostSpringMax;
  float mBallCameraBoostSpringTardis;
  float mBallCameraControlDistance;
  float x1d8_;
  float x1dc_;
  float mMinimumAlignmentSpeed;
  float mTireness;
  float mLeftStickDivisor;
  float mRightStickDivisor;
  float mMaxLeanAngle;
  float mTireToMarbleThresholdSpeed;
  float mMarbleToTireThresholdSpeed;
  float mForceToLeanGain;
  float mLeanTrackingGain;
  float x204_;
  float mBallTouchRadius;
  float x20c_;
  float mBoostBallDrainTime;
  float mBoostBallMaxChargeTime;
  float x218_;
  float mBoostBallMinChargeTime;
  float mBoostBallMinRelativeSpeedForDamage;
  float mBoostBallChargeTime0;
  float mBoostBallChargeTime1;
  float mBoostBallChargeTime2;
  float mBoostBallIncrementalSpeed0;
  float mBoostBallIncrementalSpeed1;
  float mBoostBallIncrementalSpeed2;

  friend struct STweakBallLayout;
};

struct STweakBallLayout {
  CHECK_OFFSETOF(CTweakBallMP1, mBallCameraCentroidSpringConstant, 0xa4);
  CHECK_OFFSETOF(CTweakBallMP1, x100_, 0x100);
  CHECK_OFFSETOF(CTweakBallMP1, x15c_, 0x15c);
  CHECK_OFFSETOF(CTweakBallMP1, mBallCameraChaseSpringTardis, 0x1a4);
  CHECK_OFFSETOF(CTweakBallMP1, mRightStickDivisor, 0x1ec);
  CHECK_OFFSETOF(CTweakBallMP1, mBoostBallChargeTime2, 0x22c);
  CHECK_OFFSETOF(CTweakBallMP1, mBoostBallIncrementalSpeed2, 0x238);
};
CHECK_SIZEOF(CTweakBallMP1, 0x240);

extern CTweakBallMP1* gpTweakBall;
