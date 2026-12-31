#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTargetingFilters final {
  bool x0_;
  bool x1_;
  bool x2_;
  bool x3_;

  SLdrTargetingFilters();
  SLdrTargetingFilters(SLdrTargetingFilters&& other) = default;
  ~SLdrTargetingFilters();
  SLdrTargetingFilters& operator=(SLdrTargetingFilters&& other) = default;

  static void Load(SLdrTargetingFilters& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetingFilters& from, SLdrTargetingFilters& to);
  static SLdrTargetingFilters MakeCopy(const SLdrTargetingFilters& from);
};
CHECK_SIZEOF(SLdrTargetingFilters, 0x4);
