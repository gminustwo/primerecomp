#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrMetroidPrimeMP1 final : SGOComponentProperties {
  SLdrMetroidPrimeMP1();
  SLdrMetroidPrimeMP1(SLdrMetroidPrimeMP1&& other) = default;
  ~SLdrMetroidPrimeMP1() override;
  SLdrMetroidPrimeMP1& operator=(SLdrMetroidPrimeMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrMetroidPrimeMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMetroidPrimeMP1& from, SLdrMetroidPrimeMP1& to);
  static SLdrMetroidPrimeMP1 MakeCopy(const SLdrMetroidPrimeMP1& from);
};
CHECK_SIZEOF(SLdrMetroidPrimeMP1, 0x8);
