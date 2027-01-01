// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMIDISequence.hpp"

SLdrMIDISequence::SLdrMIDISequence()
: x8_(CObjectId::Invalid())
, mMIDIStepSize(ELdrMIDIStepSize(1))
, mSequenceRhythm(ELdrSequenceRhythm(4))
, mMusicDataRetronomeTrack(ELdrMusicDataRetronomeTrack(0))
, x24_(0)
, x28_(false) {}

SLdrMIDISequence::~SLdrMIDISequence() {}

void SLdrMIDISequence::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrMIDISequence::Load(SLdrMIDISequence& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x66820efb:
      to.x8_ = CObjectId(in);
      break;
    case 0x76dca2eb:
      to.mMIDIStepSize = LdrToEnum_MIDIStepSize(in);
      break;
    case 0xbb410675:
      to.mSequenceRhythm = LdrToEnum_SequenceRhythm(in);
      break;
    case 0x6cc6bd47:
      to.mMusicDataRetronomeTrack = LdrToEnum_MusicDataRetronomeTrack(in);
      break;
    case 0x14ed45c0:
      to.x24_ = in.ReadUint32();
      break;
    case 0xf954ff1a:
      to.x28_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMIDISequence::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrMIDISequence::DeepCopyTo(const SLdrMIDISequence& from, SLdrMIDISequence& to) {
  to.x8_ = from.x8_;
  to.mMIDIStepSize = from.mMIDIStepSize;
  to.mSequenceRhythm = from.mSequenceRhythm;
  to.mMusicDataRetronomeTrack = from.mMusicDataRetronomeTrack;
  to.x24_ = from.x24_;
  to.x28_ = from.x28_;
}

SLdrMIDISequence SLdrMIDISequence::MakeCopy(const SLdrMIDISequence& from) {
  SLdrMIDISequence copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrMIDISequence);
