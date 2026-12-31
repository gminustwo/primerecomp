#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFogDynamicAttributes final {
  uint x0_;
  bool x4_;
  bool x5_;
  bool x6_;

  SLdrFogDynamicAttributes();
  SLdrFogDynamicAttributes(SLdrFogDynamicAttributes&& other) = default;
  ~SLdrFogDynamicAttributes();
  SLdrFogDynamicAttributes& operator=(SLdrFogDynamicAttributes&& other) = default;

  static void Load(SLdrFogDynamicAttributes& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFogDynamicAttributes& from, SLdrFogDynamicAttributes& to);
  static SLdrFogDynamicAttributes MakeCopy(const SLdrFogDynamicAttributes& from);
};
CHECK_SIZEOF(SLdrFogDynamicAttributes, 0x8);
