#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrChorusSettings final {
  CMayaSpline x0_;
  CMayaSpline x38_;
  CMayaSpline x70_;
  CMayaSpline xa8_;
  CMayaSpline xe0_;
  float x118_;
  float x11c_;
  float x120_;
  float x124_;
  uint x128_;

  SLdrChorusSettings();
  SLdrChorusSettings(SLdrChorusSettings&& other) = default;
  ~SLdrChorusSettings();
  SLdrChorusSettings& operator=(SLdrChorusSettings&& other) = default;

  static void Load(SLdrChorusSettings& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrChorusSettings& from, SLdrChorusSettings& to);
  static SLdrChorusSettings MakeCopy(const SLdrChorusSettings& from);
};
CHECK_SIZEOF(SLdrChorusSettings, 0x130);
