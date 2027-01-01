// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFlameThrowerMP1.hpp"

SLdrFlameThrowerMP1::SLdrFlameThrowerMP1() {}

SLdrFlameThrowerMP1::~SLdrFlameThrowerMP1() {}

void SLdrFlameThrowerMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrFlameThrowerMP1::Load(SLdrFlameThrowerMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrFlameThrowerMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFlameThrowerMP1::DeepCopyTo(const SLdrFlameThrowerMP1& from, SLdrFlameThrowerMP1& to) {
}

SLdrFlameThrowerMP1 SLdrFlameThrowerMP1::MakeCopy(const SLdrFlameThrowerMP1& from) {
  SLdrFlameThrowerMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrFlameThrowerMP1);
