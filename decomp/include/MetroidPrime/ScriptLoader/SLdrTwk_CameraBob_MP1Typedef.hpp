#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTwk_CameraBob_MP1Typedef final {
  float mCameraBobExtentX;
  float mCameraBobExtentY;
  float mCameraBobPeriod;
  float mOrbitBobScale;
  float mMaxOrbitBobScale;
  float mSlowSpeedPeriodScale;
  float mTargetMagnitudeTrackingRate;
  float mLandingBobSpringConstant;
  float mViewWanderRadius;
  float mViewWanderSpeedMin;
  float mViewWanderSpeedMax;
  float mViewWanderRollVariation;
  float mGunBobMagnitude;
  float mHelmetBobMagnitude;

  SLdrTwk_CameraBob_MP1Typedef();
  SLdrTwk_CameraBob_MP1Typedef(SLdrTwk_CameraBob_MP1Typedef&& other) = default;
  ~SLdrTwk_CameraBob_MP1Typedef();
  SLdrTwk_CameraBob_MP1Typedef& operator=(SLdrTwk_CameraBob_MP1Typedef&& other) = default;

  static void Load(SLdrTwk_CameraBob_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTwk_CameraBob_MP1Typedef& from, SLdrTwk_CameraBob_MP1Typedef& to);
  static SLdrTwk_CameraBob_MP1Typedef MakeCopy(const SLdrTwk_CameraBob_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrTwk_CameraBob_MP1Typedef, 0x38);
