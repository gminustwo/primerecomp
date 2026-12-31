#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureRuleSetData.hpp"

struct SLdrRuleSetManager final : SGOComponentProperties {
  rstl::rc_ptr< SLdrCreatureRuleSetData > x8_;

  SLdrRuleSetManager();
  SLdrRuleSetManager(SLdrRuleSetManager&& other) = default;
  ~SLdrRuleSetManager() override;
  SLdrRuleSetManager& operator=(SLdrRuleSetManager&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRuleSetManager& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRuleSetManager& from, SLdrRuleSetManager& to);
  static SLdrRuleSetManager MakeCopy(const SLdrRuleSetManager& from);
};
CHECK_SIZEOF(SLdrRuleSetManager, 0x18);
