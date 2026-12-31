#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrHorizontalMotion_MP1Typedef.hpp"

struct SLdrIdleCameraShakeData_MP1Typedef final {
  SLdrHorizontalMotion_MP1Typedef mShakerX;
  SLdrHorizontalMotion_MP1Typedef mShakerY;
  SLdrHorizontalMotion_MP1Typedef mShakerZ;
  float mDuration;
  float mSfxDist;
  float mOverrideDuration;
  float mOverrideDistance;
  ELdrCameraShakerOverrideTypeMP1 mCameraShakerOverrideTypeMP1;
  float mOverrideMagnitude;
  float mOscillationMagnitude;
  float mOscillationPeriod;
  float x8c_;
  float x90_;
  float x94_;
  ELdrCameraShakerRotationOverrideDirection mCameraShakerRotationOverrideDirection;
  bool mUseDistance;
  bool mUseOverride;
  bool mUseRotation;

  SLdrIdleCameraShakeData_MP1Typedef();
  SLdrIdleCameraShakeData_MP1Typedef(SLdrIdleCameraShakeData_MP1Typedef&& other) = default;
  ~SLdrIdleCameraShakeData_MP1Typedef();
  SLdrIdleCameraShakeData_MP1Typedef& operator=(SLdrIdleCameraShakeData_MP1Typedef&& other) = default;

  static void Load(SLdrIdleCameraShakeData_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrIdleCameraShakeData_MP1Typedef& from, SLdrIdleCameraShakeData_MP1Typedef& to);
  static SLdrIdleCameraShakeData_MP1Typedef MakeCopy(const SLdrIdleCameraShakeData_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrIdleCameraShakeData_MP1Typedef, 0xa0);
