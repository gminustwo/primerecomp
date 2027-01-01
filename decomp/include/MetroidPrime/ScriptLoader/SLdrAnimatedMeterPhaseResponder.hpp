#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAnimatedMeterPhaseResponder final : SGOComponentProperties {
  SLdrAnimatedMeterPhaseResponder();
  SLdrAnimatedMeterPhaseResponder(SLdrAnimatedMeterPhaseResponder&& other) = default;
  ~SLdrAnimatedMeterPhaseResponder() override;
  SLdrAnimatedMeterPhaseResponder& operator=(SLdrAnimatedMeterPhaseResponder&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAnimatedMeterPhaseResponder& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAnimatedMeterPhaseResponder& from, SLdrAnimatedMeterPhaseResponder& to);
  static SLdrAnimatedMeterPhaseResponder MakeCopy(const SLdrAnimatedMeterPhaseResponder& from);
};
CHECK_SIZEOF(SLdrAnimatedMeterPhaseResponder, 0x8);
