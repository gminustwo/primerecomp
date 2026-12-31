#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLogicGate final : SGOComponentProperties {
  ELdrLogicGateType mLogicGateType;

  SLdrLogicGate();
  SLdrLogicGate(SLdrLogicGate&& other) = default;
  ~SLdrLogicGate() override;
  SLdrLogicGate& operator=(SLdrLogicGate&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrLogicGate& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLogicGate& from, SLdrLogicGate& to);
  static SLdrLogicGate MakeCopy(const SLdrLogicGate& from);
};
CHECK_SIZEOF(SLdrLogicGate, 0x10);
