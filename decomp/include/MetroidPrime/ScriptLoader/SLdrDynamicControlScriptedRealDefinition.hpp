#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrDynamicControlScriptedRealDefinition final : SGOComponentProperties {
  CDataEnumValue x8_;
  float xc_;

  SLdrDynamicControlScriptedRealDefinition();
  SLdrDynamicControlScriptedRealDefinition(SLdrDynamicControlScriptedRealDefinition&& other) = default;
  ~SLdrDynamicControlScriptedRealDefinition() override;
  SLdrDynamicControlScriptedRealDefinition& operator=(SLdrDynamicControlScriptedRealDefinition&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrDynamicControlScriptedRealDefinition& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDynamicControlScriptedRealDefinition& from, SLdrDynamicControlScriptedRealDefinition& to);
  static SLdrDynamicControlScriptedRealDefinition MakeCopy(const SLdrDynamicControlScriptedRealDefinition& from);
};
CHECK_SIZEOF(SLdrDynamicControlScriptedRealDefinition, 0x10);
