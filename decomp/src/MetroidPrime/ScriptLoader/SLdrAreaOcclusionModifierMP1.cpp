// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAreaOcclusionModifierMP1.hpp"

SLdrAreaOcclusionModifierMP1::SLdrAreaOcclusionModifierMP1() {}

SLdrAreaOcclusionModifierMP1::~SLdrAreaOcclusionModifierMP1() {}

void SLdrAreaOcclusionModifierMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAreaOcclusionModifierMP1::Load(SLdrAreaOcclusionModifierMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrAreaOcclusionModifierMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAreaOcclusionModifierMP1::DeepCopyTo(const SLdrAreaOcclusionModifierMP1& from, SLdrAreaOcclusionModifierMP1& to) {
}

SLdrAreaOcclusionModifierMP1 SLdrAreaOcclusionModifierMP1::MakeCopy(const SLdrAreaOcclusionModifierMP1& from) {
  SLdrAreaOcclusionModifierMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAreaOcclusionModifierMP1);
