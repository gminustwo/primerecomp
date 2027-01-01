#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTriggerDamage final : SGOComponentProperties {
  SLdrTriggerDamage();
  SLdrTriggerDamage(SLdrTriggerDamage&& other) = default;
  ~SLdrTriggerDamage() override;
  SLdrTriggerDamage& operator=(SLdrTriggerDamage&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrTriggerDamage& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTriggerDamage& from, SLdrTriggerDamage& to);
  static SLdrTriggerDamage MakeCopy(const SLdrTriggerDamage& from);
};
CHECK_SIZEOF(SLdrTriggerDamage, 0x8);
