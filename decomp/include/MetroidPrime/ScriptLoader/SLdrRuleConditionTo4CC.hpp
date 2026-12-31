#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRuleConditionTo4CC final {
  rstl::string mName;
  rstl::string mSelf4CC;
  rstl::string mOther4CC;

  SLdrRuleConditionTo4CC();
  SLdrRuleConditionTo4CC(SLdrRuleConditionTo4CC&& other) = default;
  ~SLdrRuleConditionTo4CC();
  SLdrRuleConditionTo4CC& operator=(SLdrRuleConditionTo4CC&& other) = default;

  static void Load(SLdrRuleConditionTo4CC& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRuleConditionTo4CC& from, SLdrRuleConditionTo4CC& to);
  static SLdrRuleConditionTo4CC MakeCopy(const SLdrRuleConditionTo4CC& from);
};
CHECK_SIZEOF(SLdrRuleConditionTo4CC, 0x48);
