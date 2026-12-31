#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCounterPhaseResponder final : SGOComponentProperties {
  bool x8_;

  SLdrCounterPhaseResponder();
  SLdrCounterPhaseResponder(SLdrCounterPhaseResponder&& other) = default;
  ~SLdrCounterPhaseResponder() override;
  SLdrCounterPhaseResponder& operator=(SLdrCounterPhaseResponder&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCounterPhaseResponder& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCounterPhaseResponder& from, SLdrCounterPhaseResponder& to);
  static SLdrCounterPhaseResponder MakeCopy(const SLdrCounterPhaseResponder& from);
};
CHECK_SIZEOF(SLdrCounterPhaseResponder, 0x10);
