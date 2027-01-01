// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMIDIResponderArpeggiator.hpp"

SLdrMIDIResponderArpeggiator::SLdrMIDIResponderArpeggiator()
: mArpeggiatorMode(ELdrArpeggiatorMode(0))
, mSequenceRhythm(ELdrSequenceRhythm(4))
, x10_(1)
, x14_(0)
, x18_(true)
, x19_(true)
, x1a_(false)
, x1b_(false) {}

SLdrMIDIResponderArpeggiator::~SLdrMIDIResponderArpeggiator() {}

void SLdrMIDIResponderArpeggiator::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrMIDIResponderArpeggiator::Load(SLdrMIDIResponderArpeggiator& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfa45fd16:
      to.mArpeggiatorMode = LdrToEnum_ArpeggiatorMode(in);
      break;
    case 0xdc096705:
      to.mSequenceRhythm = LdrToEnum_SequenceRhythm(in);
      break;
    case 0x8c067ae9:
      to.x10_ = in.ReadInt32();
      break;
    case 0x33778cfa:
      to.x14_ = in.ReadUint32();
      break;
    case 0x661d76af:
      to.x18_ = in.ReadBool();
      break;
    case 0x046279a7:
      to.x19_ = in.ReadBool();
      break;
    case 0x152b8845:
      to.x1a_ = in.ReadBool();
      break;
    case 0x6391ac8a:
      to.x1b_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMIDIResponderArpeggiator::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrMIDIResponderArpeggiator::DeepCopyTo(const SLdrMIDIResponderArpeggiator& from, SLdrMIDIResponderArpeggiator& to) {
  to.mArpeggiatorMode = from.mArpeggiatorMode;
  to.mSequenceRhythm = from.mSequenceRhythm;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
  to.x19_ = from.x19_;
  to.x1a_ = from.x1a_;
  to.x1b_ = from.x1b_;
}

SLdrMIDIResponderArpeggiator SLdrMIDIResponderArpeggiator::MakeCopy(const SLdrMIDIResponderArpeggiator& from) {
  SLdrMIDIResponderArpeggiator copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrMIDIResponderArpeggiator);
