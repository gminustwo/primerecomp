// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPlayerMP1.hpp"

SLdrPlayerMP1::SLdrPlayerMP1() {}

SLdrPlayerMP1::~SLdrPlayerMP1() {}

void SLdrPlayerMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPlayerMP1::Load(SLdrPlayerMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrPlayerMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPlayerMP1::DeepCopyTo(const SLdrPlayerMP1& from, SLdrPlayerMP1& to) {
}

SLdrPlayerMP1 SLdrPlayerMP1::MakeCopy(const SLdrPlayerMP1& from) {
  SLdrPlayerMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPlayerMP1);
