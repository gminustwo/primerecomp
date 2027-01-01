// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrBombMP1.hpp"

SLdrBombMP1::SLdrBombMP1() {}

SLdrBombMP1::~SLdrBombMP1() {}

void SLdrBombMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrBombMP1::Load(SLdrBombMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrBombMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrBombMP1::DeepCopyTo(const SLdrBombMP1& from, SLdrBombMP1& to) {
}

SLdrBombMP1 SLdrBombMP1::MakeCopy(const SLdrBombMP1& from) {
  SLdrBombMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrBombMP1);
