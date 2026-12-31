// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDestroyableRockMP1Runtime.hpp"

SLdrDestroyableRockMP1Runtime::SLdrDestroyableRockMP1Runtime() {}

SLdrDestroyableRockMP1Runtime::~SLdrDestroyableRockMP1Runtime() {}

void SLdrDestroyableRockMP1Runtime::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrDestroyableRockMP1Runtime::Load(SLdrDestroyableRockMP1Runtime& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrDestroyableRockMP1Runtime::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDestroyableRockMP1Runtime::DeepCopyTo(const SLdrDestroyableRockMP1Runtime& from, SLdrDestroyableRockMP1Runtime& to) {
}

SLdrDestroyableRockMP1Runtime SLdrDestroyableRockMP1Runtime::MakeCopy(const SLdrDestroyableRockMP1Runtime& from) {
  SLdrDestroyableRockMP1Runtime copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrDestroyableRockMP1Runtime);
