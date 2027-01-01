#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrMIDIRetronome final : SGOComponentProperties {
  TSLdrVector< int > x8_;
  TSLdrVector< int > x30_;
  int x58_;
  uint x5c_;
  ELdrSequenceRhythm mSequenceRhythm;

  SLdrMIDIRetronome();
  SLdrMIDIRetronome(SLdrMIDIRetronome&& other) = default;
  ~SLdrMIDIRetronome() override;
  SLdrMIDIRetronome& operator=(SLdrMIDIRetronome&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrMIDIRetronome& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMIDIRetronome& from, SLdrMIDIRetronome& to);
  static SLdrMIDIRetronome MakeCopy(const SLdrMIDIRetronome& from);
};
CHECK_SIZEOF(SLdrMIDIRetronome, 0x68);
