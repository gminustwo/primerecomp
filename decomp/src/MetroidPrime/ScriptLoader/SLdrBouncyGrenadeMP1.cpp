// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrBouncyGrenadeMP1.hpp"

SLdrBouncyGrenadeMP1::SLdrBouncyGrenadeMP1() {}

SLdrBouncyGrenadeMP1::~SLdrBouncyGrenadeMP1() {}

void SLdrBouncyGrenadeMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrBouncyGrenadeMP1::Load(SLdrBouncyGrenadeMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrBouncyGrenadeMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrBouncyGrenadeMP1::DeepCopyTo(const SLdrBouncyGrenadeMP1& from, SLdrBouncyGrenadeMP1& to) {
}

SLdrBouncyGrenadeMP1 SLdrBouncyGrenadeMP1::MakeCopy(const SLdrBouncyGrenadeMP1& from) {
  SLdrBouncyGrenadeMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrBouncyGrenadeMP1);
