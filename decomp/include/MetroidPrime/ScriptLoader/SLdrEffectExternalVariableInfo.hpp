#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrEffectExternalVariableInfo final {
  CGuid x0_;

  SLdrEffectExternalVariableInfo();
  SLdrEffectExternalVariableInfo(SLdrEffectExternalVariableInfo&& other) = default;
  ~SLdrEffectExternalVariableInfo();
  SLdrEffectExternalVariableInfo& operator=(SLdrEffectExternalVariableInfo&& other) = default;

  static void Load(SLdrEffectExternalVariableInfo& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrEffectExternalVariableInfo& from, SLdrEffectExternalVariableInfo& to);
  static SLdrEffectExternalVariableInfo MakeCopy(const SLdrEffectExternalVariableInfo& from);
};
CHECK_SIZEOF(SLdrEffectExternalVariableInfo, 0x10);
