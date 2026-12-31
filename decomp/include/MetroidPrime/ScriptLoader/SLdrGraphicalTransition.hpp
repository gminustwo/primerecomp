#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTransitionOnTime.hpp"

struct SLdrGraphicalTransition final : SGOComponentProperties {
  TSLdrVector< SLdrTransitionOnTime > x8_;

  SLdrGraphicalTransition();
  SLdrGraphicalTransition(SLdrGraphicalTransition&& other) = default;
  ~SLdrGraphicalTransition() override;
  SLdrGraphicalTransition& operator=(SLdrGraphicalTransition&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrGraphicalTransition& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGraphicalTransition& from, SLdrGraphicalTransition& to);
  static SLdrGraphicalTransition MakeCopy(const SLdrGraphicalTransition& from);
};
CHECK_SIZEOF(SLdrGraphicalTransition, 0x30);
