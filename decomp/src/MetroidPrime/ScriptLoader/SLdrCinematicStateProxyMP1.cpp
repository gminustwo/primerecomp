// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCinematicStateProxyMP1.hpp"

SLdrCinematicStateProxyMP1::SLdrCinematicStateProxyMP1() {}

SLdrCinematicStateProxyMP1::~SLdrCinematicStateProxyMP1() {}

void SLdrCinematicStateProxyMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCinematicStateProxyMP1::Load(SLdrCinematicStateProxyMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrCinematicStateProxyMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCinematicStateProxyMP1::DeepCopyTo(const SLdrCinematicStateProxyMP1& from, SLdrCinematicStateProxyMP1& to) {
}

SLdrCinematicStateProxyMP1 SLdrCinematicStateProxyMP1::MakeCopy(const SLdrCinematicStateProxyMP1& from) {
  SLdrCinematicStateProxyMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCinematicStateProxyMP1);
