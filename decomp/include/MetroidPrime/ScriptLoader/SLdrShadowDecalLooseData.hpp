#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrShadowDecalLooseData final {
  CObjectId x0_;

  SLdrShadowDecalLooseData();
  SLdrShadowDecalLooseData(SLdrShadowDecalLooseData&& other) = default;
  ~SLdrShadowDecalLooseData();
  SLdrShadowDecalLooseData& operator=(SLdrShadowDecalLooseData&& other) = default;

  static void Load(SLdrShadowDecalLooseData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrShadowDecalLooseData& from, SLdrShadowDecalLooseData& to);
  static SLdrShadowDecalLooseData MakeCopy(const SLdrShadowDecalLooseData& from);
};
CHECK_SIZEOF(SLdrShadowDecalLooseData, 0x10);
