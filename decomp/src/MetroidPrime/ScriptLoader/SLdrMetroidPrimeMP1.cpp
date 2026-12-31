// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMetroidPrimeMP1.hpp"

SLdrMetroidPrimeMP1::SLdrMetroidPrimeMP1() {}

SLdrMetroidPrimeMP1::~SLdrMetroidPrimeMP1() {}

void SLdrMetroidPrimeMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrMetroidPrimeMP1::Load(SLdrMetroidPrimeMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrMetroidPrimeMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrMetroidPrimeMP1::DeepCopyTo(const SLdrMetroidPrimeMP1& from, SLdrMetroidPrimeMP1& to) {
}

SLdrMetroidPrimeMP1 SLdrMetroidPrimeMP1::MakeCopy(const SLdrMetroidPrimeMP1& from) {
  SLdrMetroidPrimeMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrMetroidPrimeMP1);
