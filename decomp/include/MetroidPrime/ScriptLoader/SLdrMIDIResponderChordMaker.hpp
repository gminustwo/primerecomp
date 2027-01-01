#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrChordIntervalEntry.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMIDINoteEventCriteria.hpp"

struct SLdrMIDIResponderChordMaker final : SGOComponentProperties {
  TSLdrVector< rstl::rc_ptr< SLdrMIDINoteEventCriteria > > x8_;
  TSLdrVector< SLdrChordIntervalEntry > x30_;
  ELdrChordHoldMode mChordHoldMode;
  ELdrNoteIntervalType mNoteIntervalType;
  bool x60_;
  bool x61_;

  SLdrMIDIResponderChordMaker();
  SLdrMIDIResponderChordMaker(SLdrMIDIResponderChordMaker&& other) = default;
  ~SLdrMIDIResponderChordMaker() override;
  SLdrMIDIResponderChordMaker& operator=(SLdrMIDIResponderChordMaker&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrMIDIResponderChordMaker& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMIDIResponderChordMaker& from, SLdrMIDIResponderChordMaker& to);
  static SLdrMIDIResponderChordMaker MakeCopy(const SLdrMIDIResponderChordMaker& from);
};
CHECK_SIZEOF(SLdrMIDIResponderChordMaker, 0x68);
