#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFOVInterpolationMethod.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrInterpolationOptions.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMotionInterpolationMethod.hpp"
#include "MetroidPrime/ScriptLoader/SLdrOrientationInterpolationMethod.hpp"

struct SLdrCameraInterpolation final {
  SLdrInterpolationOptions mInterpolationOptions;
  SLdrMotionInterpolationMethod mMotionInterpolationMethod;
  SLdrOrientationInterpolationMethod mOrientationInterpolationMethod;
  SLdrFOVInterpolationMethod mFOVInterpolationMethod;
  TSLdrVector< rstl::rc_ptr< SLdrICameraBehaviorData > > mBehaviors;
  bool mEnabled;
  bool mUseBehaviors;

  SLdrCameraInterpolation();
  SLdrCameraInterpolation(SLdrCameraInterpolation&& other) = default;
  ~SLdrCameraInterpolation();
  SLdrCameraInterpolation& operator=(SLdrCameraInterpolation&& other) = default;

  static void Load(SLdrCameraInterpolation& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCameraInterpolation& from, SLdrCameraInterpolation& to);
  static SLdrCameraInterpolation MakeCopy(const SLdrCameraInterpolation& from);
};
CHECK_SIZEOF(SLdrCameraInterpolation, 0x190);
