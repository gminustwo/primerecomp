#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPhaseEvent final {
  float mPhase;
  bool mForward;
  bool mBackward;

  SLdrPhaseEvent();
  SLdrPhaseEvent(SLdrPhaseEvent&& other) = default;
  ~SLdrPhaseEvent();
  SLdrPhaseEvent& operator=(SLdrPhaseEvent&& other) = default;

  static void Load(SLdrPhaseEvent& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPhaseEvent& from, SLdrPhaseEvent& to);
  static SLdrPhaseEvent MakeCopy(const SLdrPhaseEvent& from);
};
CHECK_SIZEOF(SLdrPhaseEvent, 0x8);
