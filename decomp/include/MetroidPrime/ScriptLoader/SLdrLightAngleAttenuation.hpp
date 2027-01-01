#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLightAngleAttenuation final {
  float x0_;
  float x4_;

  SLdrLightAngleAttenuation();
  SLdrLightAngleAttenuation(SLdrLightAngleAttenuation&& other) = default;
  ~SLdrLightAngleAttenuation();
  SLdrLightAngleAttenuation& operator=(SLdrLightAngleAttenuation&& other) = default;

  static void Load(SLdrLightAngleAttenuation& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLightAngleAttenuation& from, SLdrLightAngleAttenuation& to);
  static SLdrLightAngleAttenuation MakeCopy(const SLdrLightAngleAttenuation& from);
};
CHECK_SIZEOF(SLdrLightAngleAttenuation, 0x8);
