#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrChoreographyStep.hpp"

struct SLdrChoreographySequence final {
  TSLdrVector< SLdrChoreographyStep > x0_;
  ELdrChoreographyPlaybackType mChoreographyPlaybackType;
  int x2c_;
  ELdrSequenceRhythm mSequenceRhythm;
  uint x34_;
  int x38_;
  uint x3c_;
  bool x40_;
  bool x41_;
  bool x42_;

  SLdrChoreographySequence();
  SLdrChoreographySequence(SLdrChoreographySequence&& other) = default;
  ~SLdrChoreographySequence();
  SLdrChoreographySequence& operator=(SLdrChoreographySequence&& other) = default;

  static void Load(SLdrChoreographySequence& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrChoreographySequence& from, SLdrChoreographySequence& to);
  static SLdrChoreographySequence MakeCopy(const SLdrChoreographySequence& from);
};
CHECK_SIZEOF(SLdrChoreographySequence, 0x48);
