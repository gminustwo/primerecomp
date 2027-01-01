#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "Kyoto/CTimelineData.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTimerSequence final : SGOComponentProperties {
  CTimelineData mTimeline;
  uint x18_;
  float mDuration;
  uint x20_;
  float x24_;
  bool x28_;
  bool x29_;
  bool x2a_;

  SLdrTimerSequence();
  SLdrTimerSequence(SLdrTimerSequence&& other) = default;
  ~SLdrTimerSequence() override;
  SLdrTimerSequence& operator=(SLdrTimerSequence&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrTimerSequence& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTimerSequence& from, SLdrTimerSequence& to);
  static SLdrTimerSequence MakeCopy(const SLdrTimerSequence& from);
};
CHECK_SIZEOF(SLdrTimerSequence, 0x30);
