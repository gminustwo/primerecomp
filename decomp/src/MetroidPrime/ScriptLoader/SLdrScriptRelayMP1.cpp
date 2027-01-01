// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScriptRelayMP1.hpp"

SLdrScriptRelayMP1::SLdrScriptRelayMP1() {}

SLdrScriptRelayMP1::~SLdrScriptRelayMP1() {}

void SLdrScriptRelayMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrScriptRelayMP1::Load(SLdrScriptRelayMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrScriptRelayMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrScriptRelayMP1::DeepCopyTo(const SLdrScriptRelayMP1& from, SLdrScriptRelayMP1& to) {
}

SLdrScriptRelayMP1 SLdrScriptRelayMP1::MakeCopy(const SLdrScriptRelayMP1& from) {
  SLdrScriptRelayMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrScriptRelayMP1);
