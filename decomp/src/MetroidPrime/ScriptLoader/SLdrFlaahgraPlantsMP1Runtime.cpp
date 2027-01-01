// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFlaahgraPlantsMP1Runtime.hpp"

SLdrFlaahgraPlantsMP1Runtime::SLdrFlaahgraPlantsMP1Runtime() {}

SLdrFlaahgraPlantsMP1Runtime::~SLdrFlaahgraPlantsMP1Runtime() {}

void SLdrFlaahgraPlantsMP1Runtime::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrFlaahgraPlantsMP1Runtime::Load(SLdrFlaahgraPlantsMP1Runtime& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrFlaahgraPlantsMP1Runtime::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFlaahgraPlantsMP1Runtime::DeepCopyTo(const SLdrFlaahgraPlantsMP1Runtime& from, SLdrFlaahgraPlantsMP1Runtime& to) {
}

SLdrFlaahgraPlantsMP1Runtime SLdrFlaahgraPlantsMP1Runtime::MakeCopy(const SLdrFlaahgraPlantsMP1Runtime& from) {
  SLdrFlaahgraPlantsMP1Runtime copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrFlaahgraPlantsMP1Runtime);
