#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrReverbSettings final {
  CMayaSpline x0_;
  CMayaSpline x38_;
  CMayaSpline x70_;
  CMayaSpline xa8_;
  CMayaSpline xe0_;
  CMayaSpline x118_;
  ELdrReverbEarlyMode mReverbEarlyMode;
  ELdrReverbLateMode mReverbLateMode;
  float x158_;
  float x15c_;
  float x160_;
  float x164_;
  float x168_;
  float x16c_;

  SLdrReverbSettings();
  SLdrReverbSettings(SLdrReverbSettings&& other) = default;
  ~SLdrReverbSettings();
  SLdrReverbSettings& operator=(SLdrReverbSettings&& other) = default;

  static void Load(SLdrReverbSettings& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrReverbSettings& from, SLdrReverbSettings& to);
  static SLdrReverbSettings MakeCopy(const SLdrReverbSettings& from);
};
CHECK_SIZEOF(SLdrReverbSettings, 0x170);
