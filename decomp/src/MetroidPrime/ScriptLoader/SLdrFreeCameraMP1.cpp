// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFreeCameraMP1.hpp"

SLdrFreeCameraMP1::SLdrFreeCameraMP1() {}

SLdrFreeCameraMP1::~SLdrFreeCameraMP1() {}

void SLdrFreeCameraMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrFreeCameraMP1::Load(SLdrFreeCameraMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrFreeCameraMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFreeCameraMP1::DeepCopyTo(const SLdrFreeCameraMP1& from, SLdrFreeCameraMP1& to) {
}

SLdrFreeCameraMP1 SLdrFreeCameraMP1::MakeCopy(const SLdrFreeCameraMP1& from) {
  SLdrFreeCameraMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrFreeCameraMP1);
