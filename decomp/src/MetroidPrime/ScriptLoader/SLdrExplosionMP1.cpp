// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrExplosionMP1.hpp"

SLdrExplosionMP1::SLdrExplosionMP1() {}

SLdrExplosionMP1::~SLdrExplosionMP1() {}

void SLdrExplosionMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrExplosionMP1::Load(SLdrExplosionMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrExplosionMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrExplosionMP1::DeepCopyTo(const SLdrExplosionMP1& from, SLdrExplosionMP1& to) {
}

SLdrExplosionMP1 SLdrExplosionMP1::MakeCopy(const SLdrExplosionMP1& from) {
  SLdrExplosionMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrExplosionMP1);
