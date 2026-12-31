// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrVisorFlareMP1Runtime.hpp"

SLdrVisorFlareMP1Runtime::SLdrVisorFlareMP1Runtime() {}

SLdrVisorFlareMP1Runtime::~SLdrVisorFlareMP1Runtime() {}

void SLdrVisorFlareMP1Runtime::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrVisorFlareMP1Runtime::Load(SLdrVisorFlareMP1Runtime& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrVisorFlareMP1Runtime::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrVisorFlareMP1Runtime::DeepCopyTo(const SLdrVisorFlareMP1Runtime& from, SLdrVisorFlareMP1Runtime& to) {
}

SLdrVisorFlareMP1Runtime SLdrVisorFlareMP1Runtime::MakeCopy(const SLdrVisorFlareMP1Runtime& from) {
  SLdrVisorFlareMP1Runtime copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrVisorFlareMP1Runtime);
