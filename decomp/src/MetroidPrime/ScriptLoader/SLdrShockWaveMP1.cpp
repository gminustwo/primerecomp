// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrShockWaveMP1.hpp"

SLdrShockWaveMP1::SLdrShockWaveMP1() {}

SLdrShockWaveMP1::~SLdrShockWaveMP1() {}

void SLdrShockWaveMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrShockWaveMP1::Load(SLdrShockWaveMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrShockWaveMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrShockWaveMP1::DeepCopyTo(const SLdrShockWaveMP1& from, SLdrShockWaveMP1& to) {
}

SLdrShockWaveMP1 SLdrShockWaveMP1::MakeCopy(const SLdrShockWaveMP1& from) {
  SLdrShockWaveMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrShockWaveMP1);
