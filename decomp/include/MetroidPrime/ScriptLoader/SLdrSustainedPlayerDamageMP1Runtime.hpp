#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSustainedPlayerDamageMP1Runtime final : SGOComponentProperties {
  SLdrSustainedPlayerDamageMP1Runtime();
  SLdrSustainedPlayerDamageMP1Runtime(SLdrSustainedPlayerDamageMP1Runtime&& other) = default;
  ~SLdrSustainedPlayerDamageMP1Runtime() override;
  SLdrSustainedPlayerDamageMP1Runtime& operator=(SLdrSustainedPlayerDamageMP1Runtime&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSustainedPlayerDamageMP1Runtime& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSustainedPlayerDamageMP1Runtime& from, SLdrSustainedPlayerDamageMP1Runtime& to);
  static SLdrSustainedPlayerDamageMP1Runtime MakeCopy(const SLdrSustainedPlayerDamageMP1Runtime& from);
};
CHECK_SIZEOF(SLdrSustainedPlayerDamageMP1Runtime, 0x8);
