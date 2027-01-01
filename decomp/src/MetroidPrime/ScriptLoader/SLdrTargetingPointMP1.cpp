// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetingPointMP1.hpp"

SLdrTargetingPointMP1::SLdrTargetingPointMP1() {}

SLdrTargetingPointMP1::~SLdrTargetingPointMP1() {}

void SLdrTargetingPointMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrTargetingPointMP1::Load(SLdrTargetingPointMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrTargetingPointMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTargetingPointMP1::DeepCopyTo(const SLdrTargetingPointMP1& from, SLdrTargetingPointMP1& to) {
}

SLdrTargetingPointMP1 SLdrTargetingPointMP1::MakeCopy(const SLdrTargetingPointMP1& from) {
  SLdrTargetingPointMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrTargetingPointMP1);
