#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPowerBombMP1 final : SGOComponentProperties {
  SLdrPowerBombMP1();
  SLdrPowerBombMP1(SLdrPowerBombMP1&& other) = default;
  ~SLdrPowerBombMP1() override;
  SLdrPowerBombMP1& operator=(SLdrPowerBombMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPowerBombMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPowerBombMP1& from, SLdrPowerBombMP1& to);
  static SLdrPowerBombMP1 MakeCopy(const SLdrPowerBombMP1& from);
};
CHECK_SIZEOF(SLdrPowerBombMP1, 0x8);
