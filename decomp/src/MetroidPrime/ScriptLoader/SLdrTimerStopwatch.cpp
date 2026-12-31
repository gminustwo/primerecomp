// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTimerStopwatch.hpp"

SLdrTimerStopwatch::SLdrTimerStopwatch()
: x8_(0)
, mDuration(0.0f)
, mTimerStopwatchEndBehavior(ELdrTimerStopwatchEndBehavior(0))
, x14_(false)
, x15_(true) {}

SLdrTimerStopwatch::~SLdrTimerStopwatch() {}

void SLdrTimerStopwatch::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrTimerStopwatch::Load(SLdrTimerStopwatch& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc1f4a35e:
      to.x8_ = in.ReadUint32();
      break;
    case 0x64b66bfe:
      to.mDuration = in.ReadReal32();
      break;
    case 0xbb7a8f1d:
      to.mTimerStopwatchEndBehavior = LdrToEnum_TimerStopwatchEndBehavior(in);
      break;
    case 0x69b7f51c:
      to.x14_ = in.ReadBool();
      break;
    case 0xe96ea8a4:
      to.x15_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTimerStopwatch::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTimerStopwatch::DeepCopyTo(const SLdrTimerStopwatch& from, SLdrTimerStopwatch& to) {
  to.x8_ = from.x8_;
  to.mDuration = from.mDuration;
  to.mTimerStopwatchEndBehavior = from.mTimerStopwatchEndBehavior;
  to.x14_ = from.x14_;
  to.x15_ = from.x15_;
}

SLdrTimerStopwatch SLdrTimerStopwatch::MakeCopy(const SLdrTimerStopwatch& from) {
  SLdrTimerStopwatch copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrTimerStopwatch);
