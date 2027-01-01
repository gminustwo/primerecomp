// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAmbientParticleEffectPrimitiveShapeProviderMP1.hpp"

SLdrAmbientParticleEffectPrimitiveShapeProviderMP1::SLdrAmbientParticleEffectPrimitiveShapeProviderMP1() {}

SLdrAmbientParticleEffectPrimitiveShapeProviderMP1::~SLdrAmbientParticleEffectPrimitiveShapeProviderMP1() {}

void SLdrAmbientParticleEffectPrimitiveShapeProviderMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAmbientParticleEffectPrimitiveShapeProviderMP1::Load(SLdrAmbientParticleEffectPrimitiveShapeProviderMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrAmbientParticleEffectPrimitiveShapeProviderMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAmbientParticleEffectPrimitiveShapeProviderMP1::DeepCopyTo(const SLdrAmbientParticleEffectPrimitiveShapeProviderMP1& from, SLdrAmbientParticleEffectPrimitiveShapeProviderMP1& to) {
}

SLdrAmbientParticleEffectPrimitiveShapeProviderMP1 SLdrAmbientParticleEffectPrimitiveShapeProviderMP1::MakeCopy(const SLdrAmbientParticleEffectPrimitiveShapeProviderMP1& from) {
  SLdrAmbientParticleEffectPrimitiveShapeProviderMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAmbientParticleEffectPrimitiveShapeProviderMP1);
