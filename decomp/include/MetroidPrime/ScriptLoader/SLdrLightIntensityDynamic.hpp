#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLightIntensityDynamic final {
  CMayaSpline mSpline;

  SLdrLightIntensityDynamic();
  SLdrLightIntensityDynamic(SLdrLightIntensityDynamic&& other) = default;
  ~SLdrLightIntensityDynamic();
  SLdrLightIntensityDynamic& operator=(SLdrLightIntensityDynamic&& other) = default;

  static void Load(SLdrLightIntensityDynamic& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLightIntensityDynamic& from, SLdrLightIntensityDynamic& to);
  static SLdrLightIntensityDynamic MakeCopy(const SLdrLightIntensityDynamic& from);
};
CHECK_SIZEOF(SLdrLightIntensityDynamic, 0x38);
