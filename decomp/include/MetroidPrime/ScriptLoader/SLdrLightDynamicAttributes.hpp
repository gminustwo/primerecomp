#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLightDynamicAttributes final {
  float x0_;
  bool x4_;
  bool x5_;
  bool x6_;

  SLdrLightDynamicAttributes();
  SLdrLightDynamicAttributes(SLdrLightDynamicAttributes&& other) = default;
  ~SLdrLightDynamicAttributes();
  SLdrLightDynamicAttributes& operator=(SLdrLightDynamicAttributes&& other) = default;

  static void Load(SLdrLightDynamicAttributes& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLightDynamicAttributes& from, SLdrLightDynamicAttributes& to);
  static SLdrLightDynamicAttributes MakeCopy(const SLdrLightDynamicAttributes& from);
};
CHECK_SIZEOF(SLdrLightDynamicAttributes, 0x8);
