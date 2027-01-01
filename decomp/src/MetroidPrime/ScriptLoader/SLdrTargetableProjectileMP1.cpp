// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetableProjectileMP1.hpp"

SLdrTargetableProjectileMP1::SLdrTargetableProjectileMP1() {}

SLdrTargetableProjectileMP1::~SLdrTargetableProjectileMP1() {}

void SLdrTargetableProjectileMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrTargetableProjectileMP1::Load(SLdrTargetableProjectileMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrTargetableProjectileMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTargetableProjectileMP1::DeepCopyTo(const SLdrTargetableProjectileMP1& from, SLdrTargetableProjectileMP1& to) {
}

SLdrTargetableProjectileMP1 SLdrTargetableProjectileMP1::MakeCopy(const SLdrTargetableProjectileMP1& from) {
  SLdrTargetableProjectileMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrTargetableProjectileMP1);
