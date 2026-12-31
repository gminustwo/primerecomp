#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTimerSequencePhaseResponder final : SGOComponentProperties {
  CMayaSpline mSpline;

  SLdrTimerSequencePhaseResponder();
  SLdrTimerSequencePhaseResponder(SLdrTimerSequencePhaseResponder&& other) = default;
  ~SLdrTimerSequencePhaseResponder() override;
  SLdrTimerSequencePhaseResponder& operator=(SLdrTimerSequencePhaseResponder&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrTimerSequencePhaseResponder& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTimerSequencePhaseResponder& from, SLdrTimerSequencePhaseResponder& to);
  static SLdrTimerSequencePhaseResponder MakeCopy(const SLdrTimerSequencePhaseResponder& from);
};
CHECK_SIZEOF(SLdrTimerSequencePhaseResponder, 0x40);
