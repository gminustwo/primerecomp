#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Cameras/CBallCameraMP1.hpp"
#include "types.h"

// What a camera hint changes about the ball camera. The names are the GameCube game's.
class CCameraOverrideInfoMP1 {
public:
  CCameraOverrideInfoMP1(uint overrideFlags, CBallCameraMP1::EBallCameraBehaviour behavior, float minDist,
                         float maxDist, float backwardsDist, const CVector3f& lookAtOffset,
                         const CVector3f& chaseLookAtOffset, const CVector3f& ballToCam, float fov,
                         float attitudeRange, float azimuthRange, float anglePerSecond, float clampVelRange,
                         float clampRotRange, float elevation, float interpolateTime, float clampVelTime,
                         float controlInterpDur, bool x);
  virtual ~CCameraOverrideInfoMP1();

  uint mOverrideFlags;
  CBallCameraMP1::EBallCameraBehaviour mBehavior;
  float mMinDist;
  float mMaxDist;
  float mBackwardsDist;
  CVector3f mLookAtOffset;
  CVector3f mChaseLookAtOffset;
  CVector3f mBallToCam;
  float mFov;
  float mAttitudeRange;
  float mAzimuthRange;
  float mAnglePerSecond;
  float mClampVelRange;
  float mClampRotRange;
  float mElevation;
  float mInterpolateTime;
  float mClampVelTime;
  float mControlInterpDur;
  bool x68_;
};
CHECK_SIZEOF(CCameraOverrideInfoMP1, 0x70);
