// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrControlledPlatformMP1Runtime.hpp"

SLdrControlledPlatformMP1Runtime::SLdrControlledPlatformMP1Runtime() {}

SLdrControlledPlatformMP1Runtime::~SLdrControlledPlatformMP1Runtime() {}

void SLdrControlledPlatformMP1Runtime::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrControlledPlatformMP1Runtime::Load(SLdrControlledPlatformMP1Runtime& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrControlledPlatformMP1Runtime::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrControlledPlatformMP1Runtime::DeepCopyTo(const SLdrControlledPlatformMP1Runtime& from, SLdrControlledPlatformMP1Runtime& to) {
}

SLdrControlledPlatformMP1Runtime SLdrControlledPlatformMP1Runtime::MakeCopy(const SLdrControlledPlatformMP1Runtime& from) {
  SLdrControlledPlatformMP1Runtime copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrControlledPlatformMP1Runtime);
