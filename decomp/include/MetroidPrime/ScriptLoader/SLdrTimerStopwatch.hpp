#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTimerStopwatch final : SGOComponentProperties {
  uint x8_;
  float mDuration;
  ELdrTimerStopwatchEndBehavior mTimerStopwatchEndBehavior;
  bool x14_;
  bool x15_;

  SLdrTimerStopwatch();
  SLdrTimerStopwatch(SLdrTimerStopwatch&& other) = default;
  ~SLdrTimerStopwatch() override;
  SLdrTimerStopwatch& operator=(SLdrTimerStopwatch&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrTimerStopwatch& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTimerStopwatch& from, SLdrTimerStopwatch& to);
  static SLdrTimerStopwatch MakeCopy(const SLdrTimerStopwatch& from);
};
CHECK_SIZEOF(SLdrTimerStopwatch, 0x18);
