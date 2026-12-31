#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAngularSpeed_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBehaviour_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFieldOfView_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlags_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLookAtOffset_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMinSpeedDistance_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPitchConstraint_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVector_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrZOffset_MP1Typedef.hpp"

struct SLdrCameraHintMP1 final : SGOComponentProperties {
  SLdrVector_MP1Typedef mBallToCam;
  SLdrBehaviour_MP1Typedef mBehaviour;
  SLdrFlags_MP1Typedef mOverrideFlags;
  SLdrMinSpeedDistance_MP1Typedef mMinDist;
  SLdrMinSpeedDistance_MP1Typedef mMaxDist;
  SLdrMinSpeedDistance_MP1Typedef mBackwardsDist;
  SLdrLookAtOffset_MP1Typedef mLookAtOffset;
  SLdrLookAtOffset_MP1Typedef mChaseLookAtOffset;
  SLdrFieldOfView_MP1Typedef mFov;
  SLdrPitchConstraint_MP1Typedef mAttitudeRange;
  SLdrPitchConstraint_MP1Typedef mAzimuthRange;
  SLdrAngularSpeed_MP1Typedef mAnglePerSecond;
  SLdrZOffset_MP1Typedef mElevation;
  int mPriority;
  float mClampVelRange;
  float mClampRotRange;
  float mClampVelTime;
  float mInterpolateTime;
  float mControlInterpDur;
  bool xa8_;
  bool xa9_;

  SLdrCameraHintMP1();
  SLdrCameraHintMP1(SLdrCameraHintMP1&& other) = default;
  ~SLdrCameraHintMP1() override;
  SLdrCameraHintMP1& operator=(SLdrCameraHintMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCameraHintMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCameraHintMP1& from, SLdrCameraHintMP1& to);
  static SLdrCameraHintMP1 MakeCopy(const SLdrCameraHintMP1& from);
};
CHECK_SIZEOF(SLdrCameraHintMP1, 0xb0);
