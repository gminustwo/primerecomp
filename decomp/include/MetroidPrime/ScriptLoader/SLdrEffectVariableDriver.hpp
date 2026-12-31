#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrEffectExternalVariableInfo.hpp"

struct SLdrEffectVariableDriver final : SGOComponentProperties {
  SLdrEffectExternalVariableInfo mEffectExternalVariableInfo;

  SLdrEffectVariableDriver();
  SLdrEffectVariableDriver(SLdrEffectVariableDriver&& other) = default;
  ~SLdrEffectVariableDriver() override;
  SLdrEffectVariableDriver& operator=(SLdrEffectVariableDriver&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrEffectVariableDriver& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrEffectVariableDriver& from, SLdrEffectVariableDriver& to);
  static SLdrEffectVariableDriver MakeCopy(const SLdrEffectVariableDriver& from);
};
CHECK_SIZEOF(SLdrEffectVariableDriver, 0x18);
