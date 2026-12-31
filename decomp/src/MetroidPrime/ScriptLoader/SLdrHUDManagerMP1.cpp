// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrHUDManagerMP1.hpp"

SLdrHUDManagerMP1::SLdrHUDManagerMP1() {}

SLdrHUDManagerMP1::~SLdrHUDManagerMP1() {}

void SLdrHUDManagerMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrHUDManagerMP1::Load(SLdrHUDManagerMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrHUDManagerMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrHUDManagerMP1::DeepCopyTo(const SLdrHUDManagerMP1& from, SLdrHUDManagerMP1& to) {
}

SLdrHUDManagerMP1 SLdrHUDManagerMP1::MakeCopy(const SLdrHUDManagerMP1& from) {
  SLdrHUDManagerMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrHUDManagerMP1);
