#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrGameVariableAccess final : SGOComponentProperties {
  ELdrGameVariableAccessType mGameVariableAccessType;

  SLdrGameVariableAccess();
  SLdrGameVariableAccess(SLdrGameVariableAccess&& other) = default;
  ~SLdrGameVariableAccess() override;
  SLdrGameVariableAccess& operator=(SLdrGameVariableAccess&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrGameVariableAccess& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGameVariableAccess& from, SLdrGameVariableAccess& to);
  static SLdrGameVariableAccess MakeCopy(const SLdrGameVariableAccess& from);
};
CHECK_SIZEOF(SLdrGameVariableAccess, 0x10);
