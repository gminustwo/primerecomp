// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrUIRelay.hpp"

SLdrUIRelay::SLdrUIRelay() {}

SLdrUIRelay::~SLdrUIRelay() {}

void SLdrUIRelay::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrUIRelay::Load(SLdrUIRelay& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrUIRelay::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrUIRelay::DeepCopyTo(const SLdrUIRelay& from, SLdrUIRelay& to) {
}

SLdrUIRelay SLdrUIRelay::MakeCopy(const SLdrUIRelay& from) {
  SLdrUIRelay copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrUIRelay);
