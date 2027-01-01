#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLightIntensity final {
  float x0_;

  SLdrLightIntensity();
  SLdrLightIntensity(SLdrLightIntensity&& other) = default;
  ~SLdrLightIntensity();
  SLdrLightIntensity& operator=(SLdrLightIntensity&& other) = default;

  static void Load(SLdrLightIntensity& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLightIntensity& from, SLdrLightIntensity& to);
  static SLdrLightIntensity MakeCopy(const SLdrLightIntensity& from);
};
CHECK_SIZEOF(SLdrLightIntensity, 0x4);
