#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLightDistanceAttenuation final {
  ELdrLightDistanceAttenuationType mLightDistanceAttenuationType;
  float x4_;
  float x8_;

  SLdrLightDistanceAttenuation();
  SLdrLightDistanceAttenuation(SLdrLightDistanceAttenuation&& other) = default;
  ~SLdrLightDistanceAttenuation();
  SLdrLightDistanceAttenuation& operator=(SLdrLightDistanceAttenuation&& other) = default;

  static void Load(SLdrLightDistanceAttenuation& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLightDistanceAttenuation& from, SLdrLightDistanceAttenuation& to);
  static SLdrLightDistanceAttenuation MakeCopy(const SLdrLightDistanceAttenuation& from);
};
CHECK_SIZEOF(SLdrLightDistanceAttenuation, 0xc);
