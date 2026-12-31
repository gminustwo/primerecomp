// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDeathCameraEffectMP1Runtime.hpp"

SLdrDeathCameraEffectMP1Runtime::SLdrDeathCameraEffectMP1Runtime() {}

SLdrDeathCameraEffectMP1Runtime::~SLdrDeathCameraEffectMP1Runtime() {}

void SLdrDeathCameraEffectMP1Runtime::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrDeathCameraEffectMP1Runtime::Load(SLdrDeathCameraEffectMP1Runtime& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrDeathCameraEffectMP1Runtime::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDeathCameraEffectMP1Runtime::DeepCopyTo(const SLdrDeathCameraEffectMP1Runtime& from, SLdrDeathCameraEffectMP1Runtime& to) {
}

SLdrDeathCameraEffectMP1Runtime SLdrDeathCameraEffectMP1Runtime::MakeCopy(const SLdrDeathCameraEffectMP1Runtime& from) {
  SLdrDeathCameraEffectMP1Runtime copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrDeathCameraEffectMP1Runtime);
