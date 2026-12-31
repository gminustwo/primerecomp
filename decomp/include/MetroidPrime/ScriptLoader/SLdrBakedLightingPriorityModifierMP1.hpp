#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrBakedLightingPriorityModifierMP1 final : SGOComponentProperties {
  int x8_;

  SLdrBakedLightingPriorityModifierMP1();
  SLdrBakedLightingPriorityModifierMP1(SLdrBakedLightingPriorityModifierMP1&& other) = default;
  ~SLdrBakedLightingPriorityModifierMP1() override;
  SLdrBakedLightingPriorityModifierMP1& operator=(SLdrBakedLightingPriorityModifierMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrBakedLightingPriorityModifierMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrBakedLightingPriorityModifierMP1& from, SLdrBakedLightingPriorityModifierMP1& to);
  static SLdrBakedLightingPriorityModifierMP1 MakeCopy(const SLdrBakedLightingPriorityModifierMP1& from);
};
CHECK_SIZEOF(SLdrBakedLightingPriorityModifierMP1, 0x10);
