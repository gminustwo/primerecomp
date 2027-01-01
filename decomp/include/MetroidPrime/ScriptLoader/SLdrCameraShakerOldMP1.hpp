#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCameraShakerOldMP1 final : SGOComponentProperties {
  float x8_;
  float xc_;
  float x10_;
  float x14_;
  float x18_;
  float x1c_;
  float mDuration;
  float mOverrideDuration;
  float mOverrideDistance;
  ELdrCameraShakerOverrideTypeMP1 mCameraShakerOverrideTypeMP1;
  float mOverrideMagnitude;
  float mOscillationMagnitude;
  float mOscillationPeriod;
  float x3c_;
  float x40_;
  float x44_;
  ELdrCameraShakerRotationOverrideDirection mCameraShakerRotationOverrideDirection;
  bool mUseOverride;
  bool mUseRotation;

  SLdrCameraShakerOldMP1();
  SLdrCameraShakerOldMP1(SLdrCameraShakerOldMP1&& other) = default;
  ~SLdrCameraShakerOldMP1() override;
  SLdrCameraShakerOldMP1& operator=(SLdrCameraShakerOldMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCameraShakerOldMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCameraShakerOldMP1& from, SLdrCameraShakerOldMP1& to);
  static SLdrCameraShakerOldMP1 MakeCopy(const SLdrCameraShakerOldMP1& from);
};
CHECK_SIZEOF(SLdrCameraShakerOldMP1, 0x50);
