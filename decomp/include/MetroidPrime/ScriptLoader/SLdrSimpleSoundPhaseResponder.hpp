#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSimpleSoundPhaseResponder final : SGOComponentProperties {
  SLdrSimpleSoundPhaseResponder();
  SLdrSimpleSoundPhaseResponder(SLdrSimpleSoundPhaseResponder&& other) = default;
  ~SLdrSimpleSoundPhaseResponder() override;
  SLdrSimpleSoundPhaseResponder& operator=(SLdrSimpleSoundPhaseResponder&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSimpleSoundPhaseResponder& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSimpleSoundPhaseResponder& from, SLdrSimpleSoundPhaseResponder& to);
  static SLdrSimpleSoundPhaseResponder MakeCopy(const SLdrSimpleSoundPhaseResponder& from);
};
CHECK_SIZEOF(SLdrSimpleSoundPhaseResponder, 0x8);
