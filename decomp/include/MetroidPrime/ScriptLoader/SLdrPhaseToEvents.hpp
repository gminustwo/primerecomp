#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPhaseEvent.hpp"

struct SLdrPhaseToEvents final : SGOComponentProperties {
  TSLdrVector< float > x8_;
  TSLdrVector< SLdrPhaseEvent > x30_;

  SLdrPhaseToEvents();
  SLdrPhaseToEvents(SLdrPhaseToEvents&& other) = default;
  ~SLdrPhaseToEvents() override;
  SLdrPhaseToEvents& operator=(SLdrPhaseToEvents&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPhaseToEvents& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPhaseToEvents& from, SLdrPhaseToEvents& to);
  static SLdrPhaseToEvents MakeCopy(const SLdrPhaseToEvents& from);
};
CHECK_SIZEOF(SLdrPhaseToEvents, 0x58);
