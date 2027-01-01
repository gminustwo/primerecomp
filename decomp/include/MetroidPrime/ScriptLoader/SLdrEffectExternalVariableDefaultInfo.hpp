#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrEffectExternalVariableInfo.hpp"

struct SLdrEffectExternalVariableDefaultInfo final {
  SLdrEffectExternalVariableInfo mEffectExternalVariableInfo;
  CColor4f x10_;
  CVector3f x20_;
  float x2c_;
  int x30_;

  SLdrEffectExternalVariableDefaultInfo();
  SLdrEffectExternalVariableDefaultInfo(SLdrEffectExternalVariableDefaultInfo&& other) = default;
  ~SLdrEffectExternalVariableDefaultInfo();
  SLdrEffectExternalVariableDefaultInfo& operator=(SLdrEffectExternalVariableDefaultInfo&& other) = default;

  static void Load(SLdrEffectExternalVariableDefaultInfo& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrEffectExternalVariableDefaultInfo& from, SLdrEffectExternalVariableDefaultInfo& to);
  static SLdrEffectExternalVariableDefaultInfo MakeCopy(const SLdrEffectExternalVariableDefaultInfo& from);
};
CHECK_SIZEOF(SLdrEffectExternalVariableDefaultInfo, 0x34);
