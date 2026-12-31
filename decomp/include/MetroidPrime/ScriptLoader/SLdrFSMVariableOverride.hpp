#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFSMVariableOverride final {
  CStringCRC32 mVariable;
  float mValue;

  SLdrFSMVariableOverride();
  SLdrFSMVariableOverride(SLdrFSMVariableOverride&& other) = default;
  ~SLdrFSMVariableOverride();
  SLdrFSMVariableOverride& operator=(SLdrFSMVariableOverride&& other) = default;

  static void Load(SLdrFSMVariableOverride& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFSMVariableOverride& from, SLdrFSMVariableOverride& to);
  static SLdrFSMVariableOverride MakeCopy(const SLdrFSMVariableOverride& from);
};
CHECK_SIZEOF(SLdrFSMVariableOverride, 0x8);
