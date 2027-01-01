#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrDistanceCompareGroup final : SGOComponentProperties {
  SLdrDistanceCompareGroup();
  SLdrDistanceCompareGroup(SLdrDistanceCompareGroup&& other) = default;
  ~SLdrDistanceCompareGroup() override;
  SLdrDistanceCompareGroup& operator=(SLdrDistanceCompareGroup&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrDistanceCompareGroup& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDistanceCompareGroup& from, SLdrDistanceCompareGroup& to);
  static SLdrDistanceCompareGroup MakeCopy(const SLdrDistanceCompareGroup& from);
};
CHECK_SIZEOF(SLdrDistanceCompareGroup, 0x8);
