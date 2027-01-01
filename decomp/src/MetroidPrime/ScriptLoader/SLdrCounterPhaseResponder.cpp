// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCounterPhaseResponder.hpp"

SLdrCounterPhaseResponder::SLdrCounterPhaseResponder()
: x8_(false) {}

SLdrCounterPhaseResponder::~SLdrCounterPhaseResponder() {}

void SLdrCounterPhaseResponder::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCounterPhaseResponder::Load(SLdrCounterPhaseResponder& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x179074cb:
      to.x8_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCounterPhaseResponder::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCounterPhaseResponder::DeepCopyTo(const SLdrCounterPhaseResponder& from, SLdrCounterPhaseResponder& to) {
  to.x8_ = from.x8_;
}

SLdrCounterPhaseResponder SLdrCounterPhaseResponder::MakeCopy(const SLdrCounterPhaseResponder& from) {
  SLdrCounterPhaseResponder copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCounterPhaseResponder);
