#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrMIDIResponderArpeggiator final : SGOComponentProperties {
  ELdrArpeggiatorMode mArpeggiatorMode;
  ELdrSequenceRhythm mSequenceRhythm;
  int x10_;
  uint x14_;
  bool x18_;
  bool x19_;
  bool x1a_;
  bool x1b_;

  SLdrMIDIResponderArpeggiator();
  SLdrMIDIResponderArpeggiator(SLdrMIDIResponderArpeggiator&& other) = default;
  ~SLdrMIDIResponderArpeggiator() override;
  SLdrMIDIResponderArpeggiator& operator=(SLdrMIDIResponderArpeggiator&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrMIDIResponderArpeggiator& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMIDIResponderArpeggiator& from, SLdrMIDIResponderArpeggiator& to);
  static SLdrMIDIResponderArpeggiator MakeCopy(const SLdrMIDIResponderArpeggiator& from);
};
CHECK_SIZEOF(SLdrMIDIResponderArpeggiator, 0x20);
