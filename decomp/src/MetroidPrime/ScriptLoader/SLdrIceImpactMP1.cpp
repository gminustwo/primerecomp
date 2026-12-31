// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrIceImpactMP1.hpp"

SLdrIceImpactMP1::SLdrIceImpactMP1() {}

SLdrIceImpactMP1::~SLdrIceImpactMP1() {}

void SLdrIceImpactMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrIceImpactMP1::Load(SLdrIceImpactMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrIceImpactMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrIceImpactMP1::DeepCopyTo(const SLdrIceImpactMP1& from, SLdrIceImpactMP1& to) {
}

SLdrIceImpactMP1 SLdrIceImpactMP1::MakeCopy(const SLdrIceImpactMP1& from) {
  SLdrIceImpactMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}
