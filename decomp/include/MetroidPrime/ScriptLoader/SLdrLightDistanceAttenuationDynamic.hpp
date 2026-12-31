#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLightDistanceAttenuationDynamic final {
  CMayaSpline x0_;
  CMayaSpline x38_;
  ELdrLightDistanceAttenuationType mLightDistanceAttenuationType;

  SLdrLightDistanceAttenuationDynamic();
  SLdrLightDistanceAttenuationDynamic(SLdrLightDistanceAttenuationDynamic&& other) = default;
  ~SLdrLightDistanceAttenuationDynamic();
  SLdrLightDistanceAttenuationDynamic& operator=(SLdrLightDistanceAttenuationDynamic&& other) = default;

  static void Load(SLdrLightDistanceAttenuationDynamic& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLightDistanceAttenuationDynamic& from, SLdrLightDistanceAttenuationDynamic& to);
  static SLdrLightDistanceAttenuationDynamic MakeCopy(const SLdrLightDistanceAttenuationDynamic& from);
};
CHECK_SIZEOF(SLdrLightDistanceAttenuationDynamic, 0x78);
