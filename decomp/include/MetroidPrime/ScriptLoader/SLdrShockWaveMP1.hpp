#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrShockWaveMP1 final : SGOComponentProperties {
  SLdrShockWaveMP1();
  SLdrShockWaveMP1(SLdrShockWaveMP1&& other) = default;
  ~SLdrShockWaveMP1() override;
  SLdrShockWaveMP1& operator=(SLdrShockWaveMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrShockWaveMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrShockWaveMP1& from, SLdrShockWaveMP1& to);
  static SLdrShockWaveMP1 MakeCopy(const SLdrShockWaveMP1& from);
};
CHECK_SIZEOF(SLdrShockWaveMP1, 0x8);
