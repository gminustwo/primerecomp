#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRhythmMatcher final : SGOComponentProperties {
  CMayaSpline mSpline;
  ELdrRetronomePulseType mRetronomePulseType;
  uint x44_;
  uint x48_;
  ELdrMusicDataRetronomeTrack mMusicDataRetronomeTrack;

  SLdrRhythmMatcher();
  SLdrRhythmMatcher(SLdrRhythmMatcher&& other) = default;
  ~SLdrRhythmMatcher() override;
  SLdrRhythmMatcher& operator=(SLdrRhythmMatcher&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRhythmMatcher& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRhythmMatcher& from, SLdrRhythmMatcher& to);
  static SLdrRhythmMatcher MakeCopy(const SLdrRhythmMatcher& from);
};
CHECK_SIZEOF(SLdrRhythmMatcher, 0x50);
