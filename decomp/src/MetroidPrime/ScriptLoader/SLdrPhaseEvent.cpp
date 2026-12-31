// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPhaseEvent.hpp"

SLdrPhaseEvent::SLdrPhaseEvent()
: mPhase(0.0f)
, mForward(true)
, mBackward(true) {}

SLdrPhaseEvent::~SLdrPhaseEvent() {}

void SLdrPhaseEvent::Load(SLdrPhaseEvent& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf4ceb134:
      to.mPhase = in.ReadReal32();
      break;
    case 0xb908ec30:
      to.mForward = in.ReadBool();
      break;
    case 0x3e7f64e8:
      to.mBackward = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPhaseEvent::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPhaseEvent::DeepCopyTo(const SLdrPhaseEvent& from, SLdrPhaseEvent& to) {
  to.mPhase = from.mPhase;
  to.mForward = from.mForward;
  to.mBackward = from.mBackward;
}

SLdrPhaseEvent SLdrPhaseEvent::MakeCopy(const SLdrPhaseEvent& from) {
  SLdrPhaseEvent copy;
  DeepCopyTo(from, copy);
  return copy;
}
