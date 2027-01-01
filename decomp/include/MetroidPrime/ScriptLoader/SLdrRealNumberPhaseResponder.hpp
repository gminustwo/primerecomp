#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRealNumberPhaseResponder final : SGOComponentProperties {
  CMayaSpline mSpline;

  SLdrRealNumberPhaseResponder();
  SLdrRealNumberPhaseResponder(SLdrRealNumberPhaseResponder&& other) = default;
  ~SLdrRealNumberPhaseResponder() override;
  SLdrRealNumberPhaseResponder& operator=(SLdrRealNumberPhaseResponder&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRealNumberPhaseResponder& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRealNumberPhaseResponder& from, SLdrRealNumberPhaseResponder& to);
  static SLdrRealNumberPhaseResponder MakeCopy(const SLdrRealNumberPhaseResponder& from);
};
CHECK_SIZEOF(SLdrRealNumberPhaseResponder, 0x40);
