// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrChoreographySequence.hpp"

SLdrChoreographySequence::SLdrChoreographySequence()
: mChoreographyPlaybackType(ELdrChoreographyPlaybackType(0))
, x2c_(1)
, mSequenceRhythm(ELdrSequenceRhythm(4))
, x34_(0)
, x38_(-1)
, x3c_(0)
, x40_(false)
, x41_(true)
, x42_(false) {}

SLdrChoreographySequence::~SLdrChoreographySequence() {}

void SLdrChoreographySequence::Load(SLdrChoreographySequence& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x34d7d770:
      NScriptLoader::LoadStructures(to.x0_, in, context);
      break;
    case 0x9b0424de:
      to.mChoreographyPlaybackType = LdrToEnum_ChoreographyPlaybackType(in);
      break;
    case 0x2ce8d1e0:
      to.x2c_ = in.ReadInt32();
      break;
    case 0x828c21a4:
      to.mSequenceRhythm = LdrToEnum_SequenceRhythm(in);
      break;
    case 0x41added9:
      to.x34_ = in.ReadUint32();
      break;
    case 0x2b9e638e:
      to.x38_ = in.ReadInt32();
      break;
    case 0x5192ca68:
      to.x3c_ = in.ReadUint32();
      break;
    case 0x1bad5522:
      to.x40_ = in.ReadBool();
      break;
    case 0x8e15beee:
      to.x41_ = in.ReadBool();
      break;
    case 0xebb5e400:
      to.x42_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrChoreographySequence::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x34d7d770:
      NScriptLoader::AddListSize< SLdrChoreographyStep >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrChoreographySequence::DeepCopyTo(const SLdrChoreographySequence& from, SLdrChoreographySequence& to) {
  NScriptLoader::DeepCopy(from.x0_, to.x0_);
  to.mChoreographyPlaybackType = from.mChoreographyPlaybackType;
  to.x2c_ = from.x2c_;
  to.mSequenceRhythm = from.mSequenceRhythm;
  to.x34_ = from.x34_;
  to.x38_ = from.x38_;
  to.x3c_ = from.x3c_;
  to.x40_ = from.x40_;
  to.x41_ = from.x41_;
  to.x42_ = from.x42_;
}

SLdrChoreographySequence SLdrChoreographySequence::MakeCopy(const SLdrChoreographySequence& from) {
  SLdrChoreographySequence copy;
  DeepCopyTo(from, copy);
  return copy;
}
