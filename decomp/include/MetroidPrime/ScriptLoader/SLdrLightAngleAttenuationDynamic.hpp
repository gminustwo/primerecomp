#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLightAngleAttenuationDynamic final {
  CMayaSpline x0_;
  CMayaSpline x38_;

  SLdrLightAngleAttenuationDynamic();
  SLdrLightAngleAttenuationDynamic(SLdrLightAngleAttenuationDynamic&& other) = default;
  ~SLdrLightAngleAttenuationDynamic();
  SLdrLightAngleAttenuationDynamic& operator=(SLdrLightAngleAttenuationDynamic&& other) = default;

  static void Load(SLdrLightAngleAttenuationDynamic& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLightAngleAttenuationDynamic& from, SLdrLightAngleAttenuationDynamic& to);
  static SLdrLightAngleAttenuationDynamic MakeCopy(const SLdrLightAngleAttenuationDynamic& from);
};
CHECK_SIZEOF(SLdrLightAngleAttenuationDynamic, 0x70);
