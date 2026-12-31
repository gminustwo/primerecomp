// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrEffectProxyMP1.hpp"

SLdrEffectProxyMP1::SLdrEffectProxyMP1() {}

SLdrEffectProxyMP1::~SLdrEffectProxyMP1() {}

void SLdrEffectProxyMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrEffectProxyMP1::Load(SLdrEffectProxyMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrEffectProxyMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrEffectProxyMP1::DeepCopyTo(const SLdrEffectProxyMP1& from, SLdrEffectProxyMP1& to) {
}

SLdrEffectProxyMP1 SLdrEffectProxyMP1::MakeCopy(const SLdrEffectProxyMP1& from) {
  SLdrEffectProxyMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrEffectProxyMP1);
