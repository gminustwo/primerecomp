// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPoisonProjectileMP1.hpp"

SLdrPoisonProjectileMP1::SLdrPoisonProjectileMP1() {}

SLdrPoisonProjectileMP1::~SLdrPoisonProjectileMP1() {}

void SLdrPoisonProjectileMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPoisonProjectileMP1::Load(SLdrPoisonProjectileMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrPoisonProjectileMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPoisonProjectileMP1::DeepCopyTo(const SLdrPoisonProjectileMP1& from, SLdrPoisonProjectileMP1& to) {
}

SLdrPoisonProjectileMP1 SLdrPoisonProjectileMP1::MakeCopy(const SLdrPoisonProjectileMP1& from) {
  SLdrPoisonProjectileMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPoisonProjectileMP1);
