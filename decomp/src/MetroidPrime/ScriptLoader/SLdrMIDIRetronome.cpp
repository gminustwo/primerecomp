// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMIDIRetronome.hpp"

SLdrMIDIRetronome::SLdrMIDIRetronome()
: x58_(1)
, x5c_(0)
, mSequenceRhythm(ELdrSequenceRhythm(4)) {}

SLdrMIDIRetronome::~SLdrMIDIRetronome() {}

void SLdrMIDIRetronome::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrMIDIRetronome::Load(SLdrMIDIRetronome& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa0a36d57:
      NScriptLoader::LoadValues(to.x8_, in, context);
      break;
    case 0x16714c55:
      NScriptLoader::LoadValues(to.x30_, in, context);
      break;
    case 0xab03eeaa:
      to.x58_ = in.ReadInt32();
      break;
    case 0x6c091260:
      to.x5c_ = in.ReadUint32();
      break;
    case 0x348ddaf2:
      to.mSequenceRhythm = LdrToEnum_SequenceRhythm(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMIDIRetronome::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa0a36d57:
      NScriptLoader::AddValuesSize< int >(size, in);
      in.SkipAhead(bytes);
      break;
    case 0x16714c55:
      NScriptLoader::AddValuesSize< int >(size, in);
      in.SkipAhead(bytes);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrMIDIRetronome::DeepCopyTo(const SLdrMIDIRetronome& from, SLdrMIDIRetronome& to) {
  to.x8_ = from.x8_;
  to.x30_ = from.x30_;
  to.x58_ = from.x58_;
  to.x5c_ = from.x5c_;
  to.mSequenceRhythm = from.mSequenceRhythm;
}

SLdrMIDIRetronome SLdrMIDIRetronome::MakeCopy(const SLdrMIDIRetronome& from) {
  SLdrMIDIRetronome copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrMIDIRetronome);
