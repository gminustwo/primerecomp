#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrObjectTypeFilter final {
  bool x0_;

  SLdrObjectTypeFilter();
  SLdrObjectTypeFilter(SLdrObjectTypeFilter&& other) = default;
  ~SLdrObjectTypeFilter();
  SLdrObjectTypeFilter& operator=(SLdrObjectTypeFilter&& other) = default;

  static void Load(SLdrObjectTypeFilter& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrObjectTypeFilter& from, SLdrObjectTypeFilter& to);
  static SLdrObjectTypeFilter MakeCopy(const SLdrObjectTypeFilter& from);
};
CHECK_SIZEOF(SLdrObjectTypeFilter, 0x1);
