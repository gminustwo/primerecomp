// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFlaahgraProjectileMP1Runtime.hpp"

SLdrFlaahgraProjectileMP1Runtime::SLdrFlaahgraProjectileMP1Runtime() {}

SLdrFlaahgraProjectileMP1Runtime::~SLdrFlaahgraProjectileMP1Runtime() {}

void SLdrFlaahgraProjectileMP1Runtime::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrFlaahgraProjectileMP1Runtime::Load(SLdrFlaahgraProjectileMP1Runtime& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrFlaahgraProjectileMP1Runtime::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFlaahgraProjectileMP1Runtime::DeepCopyTo(const SLdrFlaahgraProjectileMP1Runtime& from, SLdrFlaahgraProjectileMP1Runtime& to) {
}

SLdrFlaahgraProjectileMP1Runtime SLdrFlaahgraProjectileMP1Runtime::MakeCopy(const SLdrFlaahgraProjectileMP1Runtime& from) {
  SLdrFlaahgraProjectileMP1Runtime copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrFlaahgraProjectileMP1Runtime);
