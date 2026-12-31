#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCombatStateConditionCommonData final {
  CDataEnumValue x0_;

  SLdrCombatStateConditionCommonData();
  SLdrCombatStateConditionCommonData(SLdrCombatStateConditionCommonData&& other) = default;
  ~SLdrCombatStateConditionCommonData();
  SLdrCombatStateConditionCommonData& operator=(SLdrCombatStateConditionCommonData&& other) = default;

  static void Load(SLdrCombatStateConditionCommonData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCombatStateConditionCommonData& from, SLdrCombatStateConditionCommonData& to);
  static SLdrCombatStateConditionCommonData MakeCopy(const SLdrCombatStateConditionCommonData& from);
};
CHECK_SIZEOF(SLdrCombatStateConditionCommonData, 0x4);
