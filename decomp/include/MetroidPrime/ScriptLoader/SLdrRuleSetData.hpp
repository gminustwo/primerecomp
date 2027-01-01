#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRuleSetData final {
  TSLdrVector< CObjectId > x0_;

  SLdrRuleSetData();
  SLdrRuleSetData(SLdrRuleSetData&& other) = default;
  ~SLdrRuleSetData();
  SLdrRuleSetData& operator=(SLdrRuleSetData&& other) = default;

  static void Load(SLdrRuleSetData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRuleSetData& from, SLdrRuleSetData& to);
  static SLdrRuleSetData MakeCopy(const SLdrRuleSetData& from);
};
CHECK_SIZEOF(SLdrRuleSetData, 0x28);
