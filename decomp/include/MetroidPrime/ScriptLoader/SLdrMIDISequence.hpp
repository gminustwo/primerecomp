#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrMIDISequence final : SGOComponentProperties {
  CObjectId x8_;
  ELdrMIDIStepSize mMIDIStepSize;
  ELdrSequenceRhythm mSequenceRhythm;
  ELdrMusicDataRetronomeTrack mMusicDataRetronomeTrack;
  uint x24_;
  bool x28_;

  SLdrMIDISequence();
  SLdrMIDISequence(SLdrMIDISequence&& other) = default;
  ~SLdrMIDISequence() override;
  SLdrMIDISequence& operator=(SLdrMIDISequence&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrMIDISequence& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMIDISequence& from, SLdrMIDISequence& to);
  static SLdrMIDISequence MakeCopy(const SLdrMIDISequence& from);
};
CHECK_SIZEOF(SLdrMIDISequence, 0x30);
