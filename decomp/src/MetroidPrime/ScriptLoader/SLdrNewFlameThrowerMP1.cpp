// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrNewFlameThrowerMP1.hpp"

SLdrNewFlameThrowerMP1::SLdrNewFlameThrowerMP1() {}

SLdrNewFlameThrowerMP1::~SLdrNewFlameThrowerMP1() {}

void SLdrNewFlameThrowerMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrNewFlameThrowerMP1::Load(SLdrNewFlameThrowerMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrNewFlameThrowerMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrNewFlameThrowerMP1::DeepCopyTo(const SLdrNewFlameThrowerMP1& from, SLdrNewFlameThrowerMP1& to) {
}

SLdrNewFlameThrowerMP1 SLdrNewFlameThrowerMP1::MakeCopy(const SLdrNewFlameThrowerMP1& from) {
  SLdrNewFlameThrowerMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrNewFlameThrowerMP1);
