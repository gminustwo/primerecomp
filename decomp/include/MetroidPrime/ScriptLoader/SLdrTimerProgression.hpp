#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTimerProgression final : SGOComponentProperties {
  float mDuration;
  uint xc_;
  bool x10_;
  bool x11_;

  SLdrTimerProgression();
  SLdrTimerProgression(SLdrTimerProgression&& other) = default;
  ~SLdrTimerProgression() override;
  SLdrTimerProgression& operator=(SLdrTimerProgression&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrTimerProgression& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTimerProgression& from, SLdrTimerProgression& to);
  static SLdrTimerProgression MakeCopy(const SLdrTimerProgression& from);
};
CHECK_SIZEOF(SLdrTimerProgression, 0x18);
