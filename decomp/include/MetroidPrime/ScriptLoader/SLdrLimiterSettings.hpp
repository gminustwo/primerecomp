#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLimiterSettings final {
  float x0_;
  float x4_;
  float x8_;

  SLdrLimiterSettings();
  SLdrLimiterSettings(SLdrLimiterSettings&& other) = default;
  ~SLdrLimiterSettings();
  SLdrLimiterSettings& operator=(SLdrLimiterSettings&& other) = default;

  static void Load(SLdrLimiterSettings& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLimiterSettings& from, SLdrLimiterSettings& to);
  static SLdrLimiterSettings MakeCopy(const SLdrLimiterSettings& from);
};
CHECK_SIZEOF(SLdrLimiterSettings, 0xc);
