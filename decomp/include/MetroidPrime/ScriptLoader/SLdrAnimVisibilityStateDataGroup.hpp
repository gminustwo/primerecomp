#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimVisibilityStateData.hpp"

struct SLdrAnimVisibilityStateDataGroup final {
  TSLdrVector< SLdrAnimVisibilityStateData > x0_;

  SLdrAnimVisibilityStateDataGroup();
  SLdrAnimVisibilityStateDataGroup(SLdrAnimVisibilityStateDataGroup&& other) = default;
  ~SLdrAnimVisibilityStateDataGroup();
  SLdrAnimVisibilityStateDataGroup& operator=(SLdrAnimVisibilityStateDataGroup&& other) = default;

  static void Load(SLdrAnimVisibilityStateDataGroup& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAnimVisibilityStateDataGroup& from, SLdrAnimVisibilityStateDataGroup& to);
  static SLdrAnimVisibilityStateDataGroup MakeCopy(const SLdrAnimVisibilityStateDataGroup& from);
};
CHECK_SIZEOF(SLdrAnimVisibilityStateDataGroup, 0x28);
