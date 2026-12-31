// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTimerSequencePhaseResponder.hpp"

SLdrTimerSequencePhaseResponder::SLdrTimerSequencePhaseResponder() {}

SLdrTimerSequencePhaseResponder::~SLdrTimerSequencePhaseResponder() {}

void SLdrTimerSequencePhaseResponder::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrTimerSequencePhaseResponder::Load(SLdrTimerSequencePhaseResponder& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x850ebbd1:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTimerSequencePhaseResponder::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x850ebbd1:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTimerSequencePhaseResponder::DeepCopyTo(const SLdrTimerSequencePhaseResponder& from, SLdrTimerSequencePhaseResponder& to) {
  to.mSpline = from.mSpline;
}

SLdrTimerSequencePhaseResponder SLdrTimerSequencePhaseResponder::MakeCopy(const SLdrTimerSequencePhaseResponder& from) {
  SLdrTimerSequencePhaseResponder copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrTimerSequencePhaseResponder);
