#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrScriptDataRuleConditionPayload final : STypedefInterfaceProperties {
  CStringCRC32 x8_;
  bool xc_;

  SLdrScriptDataRuleConditionPayload();
  SLdrScriptDataRuleConditionPayload(SLdrScriptDataRuleConditionPayload&& other) = default;
  ~SLdrScriptDataRuleConditionPayload() override;
  SLdrScriptDataRuleConditionPayload& operator=(SLdrScriptDataRuleConditionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrScriptDataRuleConditionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScriptDataRuleConditionPayload& from, SLdrScriptDataRuleConditionPayload& to);
  static SLdrScriptDataRuleConditionPayload MakeCopy(const SLdrScriptDataRuleConditionPayload& from);
};
CHECK_SIZEOF(SLdrScriptDataRuleConditionPayload, 0x10);
