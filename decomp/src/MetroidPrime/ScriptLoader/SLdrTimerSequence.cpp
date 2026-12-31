// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTimerSequence.hpp"

SLdrTimerSequence::SLdrTimerSequence()
: x18_(0)
, mDuration(0.0f)
, x20_(0)
, x24_(1.0f)
, x28_(false)
, x29_(false)
, x2a_(false) {}

SLdrTimerSequence::~SLdrTimerSequence() {}

void SLdrTimerSequence::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrTimerSequence::Load(SLdrTimerSequence& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa835fd69:
      to.mTimeline = CTimelineData(in);
      break;
    case 0xc1b65ed5:
      to.x18_ = in.ReadUint32();
      break;
    case 0xaf069ef4:
      to.mDuration = in.ReadReal32();
      break;
    case 0x9c5ce296:
      to.x20_ = in.ReadUint32();
      break;
    case 0x539686f8:
      to.x24_ = in.ReadReal32();
      break;
    case 0x84b0b3fb:
      to.x28_ = in.ReadBool();
      break;
    case 0x61e5abe2:
      to.x29_ = in.ReadBool();
      break;
    case 0x07a19707:
      to.x2a_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTimerSequence::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTimerSequence::DeepCopyTo(const SLdrTimerSequence& from, SLdrTimerSequence& to) {
  to.mTimeline = from.mTimeline;
  to.x18_ = from.x18_;
  to.mDuration = from.mDuration;
  to.x20_ = from.x20_;
  to.x24_ = from.x24_;
  to.x28_ = from.x28_;
  to.x29_ = from.x29_;
  to.x2a_ = from.x2a_;
}

SLdrTimerSequence SLdrTimerSequence::MakeCopy(const SLdrTimerSequence& from) {
  SLdrTimerSequence copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrTimerSequence);
