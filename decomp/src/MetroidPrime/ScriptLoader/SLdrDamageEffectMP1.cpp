// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDamageEffectMP1.hpp"

SLdrDamageEffectMP1::SLdrDamageEffectMP1() {}

SLdrDamageEffectMP1::~SLdrDamageEffectMP1() {}

void SLdrDamageEffectMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrDamageEffectMP1::Load(SLdrDamageEffectMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrDamageEffectMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDamageEffectMP1::DeepCopyTo(const SLdrDamageEffectMP1& from, SLdrDamageEffectMP1& to) {
}

SLdrDamageEffectMP1 SLdrDamageEffectMP1::MakeCopy(const SLdrDamageEffectMP1& from) {
  SLdrDamageEffectMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrDamageEffectMP1);
