// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrHUDBillboardEffectMP1.hpp"

SLdrHUDBillboardEffectMP1::SLdrHUDBillboardEffectMP1() {}

SLdrHUDBillboardEffectMP1::~SLdrHUDBillboardEffectMP1() {}

void SLdrHUDBillboardEffectMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrHUDBillboardEffectMP1::Load(SLdrHUDBillboardEffectMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrHUDBillboardEffectMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrHUDBillboardEffectMP1::DeepCopyTo(const SLdrHUDBillboardEffectMP1& from, SLdrHUDBillboardEffectMP1& to) {
}

SLdrHUDBillboardEffectMP1 SLdrHUDBillboardEffectMP1::MakeCopy(const SLdrHUDBillboardEffectMP1& from) {
  SLdrHUDBillboardEffectMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}
