// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPhazonDriverMP1.hpp"

SLdrPhazonDriverMP1::SLdrPhazonDriverMP1() {}

SLdrPhazonDriverMP1::~SLdrPhazonDriverMP1() {}

void SLdrPhazonDriverMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPhazonDriverMP1::Load(SLdrPhazonDriverMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrPhazonDriverMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPhazonDriverMP1::DeepCopyTo(const SLdrPhazonDriverMP1& from, SLdrPhazonDriverMP1& to) {
}

SLdrPhazonDriverMP1 SLdrPhazonDriverMP1::MakeCopy(const SLdrPhazonDriverMP1& from) {
  SLdrPhazonDriverMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPhazonDriverMP1);
