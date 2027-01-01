#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrScreenCoverageTrigger final : SGOComponentProperties {
  float x8_;
  float xc_;

  SLdrScreenCoverageTrigger();
  SLdrScreenCoverageTrigger(SLdrScreenCoverageTrigger&& other) = default;
  ~SLdrScreenCoverageTrigger() override;
  SLdrScreenCoverageTrigger& operator=(SLdrScreenCoverageTrigger&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrScreenCoverageTrigger& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScreenCoverageTrigger& from, SLdrScreenCoverageTrigger& to);
  static SLdrScreenCoverageTrigger MakeCopy(const SLdrScreenCoverageTrigger& from);
};
CHECK_SIZEOF(SLdrScreenCoverageTrigger, 0x10);
