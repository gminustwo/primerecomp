// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrEnergyProjectileMP1.hpp"

SLdrEnergyProjectileMP1::SLdrEnergyProjectileMP1() {}

SLdrEnergyProjectileMP1::~SLdrEnergyProjectileMP1() {}

void SLdrEnergyProjectileMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrEnergyProjectileMP1::Load(SLdrEnergyProjectileMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrEnergyProjectileMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrEnergyProjectileMP1::DeepCopyTo(const SLdrEnergyProjectileMP1& from, SLdrEnergyProjectileMP1& to) {
}

SLdrEnergyProjectileMP1 SLdrEnergyProjectileMP1::MakeCopy(const SLdrEnergyProjectileMP1& from) {
  SLdrEnergyProjectileMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrEnergyProjectileMP1);
