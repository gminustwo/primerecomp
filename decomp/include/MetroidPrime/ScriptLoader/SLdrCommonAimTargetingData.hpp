#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCommonAimTargetingData final {
  CDataEnumValue x0_;

  SLdrCommonAimTargetingData();
  SLdrCommonAimTargetingData(SLdrCommonAimTargetingData&& other) = default;
  ~SLdrCommonAimTargetingData();
  SLdrCommonAimTargetingData& operator=(SLdrCommonAimTargetingData&& other) = default;

  static void Load(SLdrCommonAimTargetingData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCommonAimTargetingData& from, SLdrCommonAimTargetingData& to);
  static SLdrCommonAimTargetingData MakeCopy(const SLdrCommonAimTargetingData& from);
};
CHECK_SIZEOF(SLdrCommonAimTargetingData, 0x4);
