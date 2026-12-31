#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrHealthPhase.hpp"

struct SLdrHealthPhases final : SGOComponentProperties {
  TSLdrVector< SLdrHealthPhase > x8_;
  bool x30_;

  SLdrHealthPhases();
  SLdrHealthPhases(SLdrHealthPhases&& other) = default;
  ~SLdrHealthPhases() override;
  SLdrHealthPhases& operator=(SLdrHealthPhases&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrHealthPhases& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrHealthPhases& from, SLdrHealthPhases& to);
  static SLdrHealthPhases MakeCopy(const SLdrHealthPhases& from);
};
CHECK_SIZEOF(SLdrHealthPhases, 0x38);
