// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCinematicMP1.hpp"

SLdrCinematicMP1::SLdrCinematicMP1() {}

SLdrCinematicMP1::~SLdrCinematicMP1() {}

void SLdrCinematicMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCinematicMP1::Load(SLdrCinematicMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrCinematicMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCinematicMP1::DeepCopyTo(const SLdrCinematicMP1& from, SLdrCinematicMP1& to) {
}

SLdrCinematicMP1 SLdrCinematicMP1::MakeCopy(const SLdrCinematicMP1& from) {
  SLdrCinematicMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCinematicMP1);
