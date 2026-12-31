// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSustainedPlayerDamageMP1Runtime.hpp"

SLdrSustainedPlayerDamageMP1Runtime::SLdrSustainedPlayerDamageMP1Runtime() {}

SLdrSustainedPlayerDamageMP1Runtime::~SLdrSustainedPlayerDamageMP1Runtime() {}

void SLdrSustainedPlayerDamageMP1Runtime::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSustainedPlayerDamageMP1Runtime::Load(SLdrSustainedPlayerDamageMP1Runtime& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrSustainedPlayerDamageMP1Runtime::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSustainedPlayerDamageMP1Runtime::DeepCopyTo(const SLdrSustainedPlayerDamageMP1Runtime& from, SLdrSustainedPlayerDamageMP1Runtime& to) {
}

SLdrSustainedPlayerDamageMP1Runtime SLdrSustainedPlayerDamageMP1Runtime::MakeCopy(const SLdrSustainedPlayerDamageMP1Runtime& from) {
  SLdrSustainedPlayerDamageMP1Runtime copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSustainedPlayerDamageMP1Runtime);
