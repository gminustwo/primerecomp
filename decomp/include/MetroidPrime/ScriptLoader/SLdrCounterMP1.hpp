#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCounterMP1 final : SGOComponentProperties {
  int mInitial;
  int mMax;
  bool mAutoReset;

  SLdrCounterMP1();
  SLdrCounterMP1(SLdrCounterMP1&& other) = default;
  ~SLdrCounterMP1() override;
  SLdrCounterMP1& operator=(SLdrCounterMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCounterMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCounterMP1& from, SLdrCounterMP1& to);
  static SLdrCounterMP1 MakeCopy(const SLdrCounterMP1& from);
};
CHECK_SIZEOF(SLdrCounterMP1, 0x18);
