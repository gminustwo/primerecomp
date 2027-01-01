// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrElectricBeamProjectileMP1Runtime.hpp"

SLdrElectricBeamProjectileMP1Runtime::SLdrElectricBeamProjectileMP1Runtime() {}

SLdrElectricBeamProjectileMP1Runtime::~SLdrElectricBeamProjectileMP1Runtime() {}

void SLdrElectricBeamProjectileMP1Runtime::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrElectricBeamProjectileMP1Runtime::Load(SLdrElectricBeamProjectileMP1Runtime& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrElectricBeamProjectileMP1Runtime::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrElectricBeamProjectileMP1Runtime::DeepCopyTo(const SLdrElectricBeamProjectileMP1Runtime& from, SLdrElectricBeamProjectileMP1Runtime& to) {
}

SLdrElectricBeamProjectileMP1Runtime SLdrElectricBeamProjectileMP1Runtime::MakeCopy(const SLdrElectricBeamProjectileMP1Runtime& from) {
  SLdrElectricBeamProjectileMP1Runtime copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrElectricBeamProjectileMP1Runtime);
