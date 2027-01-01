// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrIceAttackProjectileMP1.hpp"

SLdrIceAttackProjectileMP1::SLdrIceAttackProjectileMP1() {}

SLdrIceAttackProjectileMP1::~SLdrIceAttackProjectileMP1() {}

void SLdrIceAttackProjectileMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrIceAttackProjectileMP1::Load(SLdrIceAttackProjectileMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrIceAttackProjectileMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrIceAttackProjectileMP1::DeepCopyTo(const SLdrIceAttackProjectileMP1& from, SLdrIceAttackProjectileMP1& to) {
}

SLdrIceAttackProjectileMP1 SLdrIceAttackProjectileMP1::MakeCopy(const SLdrIceAttackProjectileMP1& from) {
  SLdrIceAttackProjectileMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrIceAttackProjectileMP1);
