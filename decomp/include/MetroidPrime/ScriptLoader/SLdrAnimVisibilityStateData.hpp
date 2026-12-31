#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrExplosionData.hpp"

struct SLdrAnimVisibilityStateData final {
  rstl::string x0_;
  SLdrExplosionData x18_;
  SLdrExplosionData x50_;
  rstl::string x88_;

  SLdrAnimVisibilityStateData();
  SLdrAnimVisibilityStateData(SLdrAnimVisibilityStateData&& other) = default;
  ~SLdrAnimVisibilityStateData();
  SLdrAnimVisibilityStateData& operator=(SLdrAnimVisibilityStateData&& other) = default;

  static void Load(SLdrAnimVisibilityStateData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAnimVisibilityStateData& from, SLdrAnimVisibilityStateData& to);
  static SLdrAnimVisibilityStateData MakeCopy(const SLdrAnimVisibilityStateData& from);
};
CHECK_SIZEOF(SLdrAnimVisibilityStateData, 0xa0);
