// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMIDIResponderChordMaker.hpp"

SLdrMIDIResponderChordMaker::SLdrMIDIResponderChordMaker()
: mChordHoldMode(ELdrChordHoldMode(1))
, mNoteIntervalType(ELdrNoteIntervalType(0))
, x60_(true)
, x61_(true) {}

SLdrMIDIResponderChordMaker::~SLdrMIDIResponderChordMaker() {}

void SLdrMIDIResponderChordMaker::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrMIDIResponderChordMaker::Load(SLdrMIDIResponderChordMaker& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdcf441bc:
      NScriptLoader::LoadTypedefs(to.x8_, in, context);
      break;
    case 0x6061c510:
      NScriptLoader::LoadStructures(to.x30_, in, context);
      break;
    case 0x90600b59:
      to.mChordHoldMode = LdrToEnum_ChordHoldMode(in);
      break;
    case 0x12ab32d3:
      to.mNoteIntervalType = LdrToEnum_NoteIntervalType(in);
      break;
    case 0xbde3a9c0:
      to.x60_ = in.ReadBool();
      break;
    case 0x7e94b5b9:
      to.x61_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMIDIResponderChordMaker::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdcf441bc:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrMIDINoteEventCriteria > >(size, in);
      break;
    case 0x6061c510:
      NScriptLoader::AddListSize< SLdrChordIntervalEntry >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrMIDIResponderChordMaker::DeepCopyTo(const SLdrMIDIResponderChordMaker& from, SLdrMIDIResponderChordMaker& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  NScriptLoader::DeepCopy(from.x30_, to.x30_);
  to.mChordHoldMode = from.mChordHoldMode;
  to.mNoteIntervalType = from.mNoteIntervalType;
  to.x60_ = from.x60_;
  to.x61_ = from.x61_;
}

SLdrMIDIResponderChordMaker SLdrMIDIResponderChordMaker::MakeCopy(const SLdrMIDIResponderChordMaker& from) {
  SLdrMIDIResponderChordMaker copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrMIDIResponderChordMaker);
