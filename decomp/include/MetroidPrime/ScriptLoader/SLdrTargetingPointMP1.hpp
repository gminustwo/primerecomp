#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTargetingPointMP1 final : SGOComponentProperties {
  SLdrTargetingPointMP1();
  SLdrTargetingPointMP1(SLdrTargetingPointMP1&& other) = default;
  ~SLdrTargetingPointMP1() override;
  SLdrTargetingPointMP1& operator=(SLdrTargetingPointMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrTargetingPointMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetingPointMP1& from, SLdrTargetingPointMP1& to);
  static SLdrTargetingPointMP1 MakeCopy(const SLdrTargetingPointMP1& from);
};
CHECK_SIZEOF(SLdrTargetingPointMP1, 0x8);
