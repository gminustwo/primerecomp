// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMissileTargetMP1.hpp"

SLdrMissileTargetMP1::SLdrMissileTargetMP1() {}

SLdrMissileTargetMP1::~SLdrMissileTargetMP1() {}

void SLdrMissileTargetMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrMissileTargetMP1::Load(SLdrMissileTargetMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrMissileTargetMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrMissileTargetMP1::DeepCopyTo(const SLdrMissileTargetMP1& from, SLdrMissileTargetMP1& to) {
}

SLdrMissileTargetMP1 SLdrMissileTargetMP1::MakeCopy(const SLdrMissileTargetMP1& from) {
  SLdrMissileTargetMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrMissileTargetMP1);
