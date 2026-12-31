// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPowerBombMP1.hpp"

SLdrPowerBombMP1::SLdrPowerBombMP1() {}

SLdrPowerBombMP1::~SLdrPowerBombMP1() {}

void SLdrPowerBombMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPowerBombMP1::Load(SLdrPowerBombMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrPowerBombMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPowerBombMP1::DeepCopyTo(const SLdrPowerBombMP1& from, SLdrPowerBombMP1& to) {
}

SLdrPowerBombMP1 SLdrPowerBombMP1::MakeCopy(const SLdrPowerBombMP1& from) {
  SLdrPowerBombMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPowerBombMP1);
