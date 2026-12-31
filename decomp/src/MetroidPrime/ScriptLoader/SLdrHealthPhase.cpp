// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrHealthPhase.hpp"

SLdrHealthPhase::SLdrHealthPhase()
: x0_(1e+02f) {}

SLdrHealthPhase::~SLdrHealthPhase() {}

void SLdrHealthPhase::Load(SLdrHealthPhase& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5f6f4037:
      to.x0_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrHealthPhase::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrHealthPhase::DeepCopyTo(const SLdrHealthPhase& from, SLdrHealthPhase& to) {
  to.x0_ = from.x0_;
}

SLdrHealthPhase SLdrHealthPhase::MakeCopy(const SLdrHealthPhase& from) {
  SLdrHealthPhase copy;
  DeepCopyTo(from, copy);
  return copy;
}
