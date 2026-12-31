// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrWaveBusterMP1.hpp"

SLdrWaveBusterMP1::SLdrWaveBusterMP1() {}

SLdrWaveBusterMP1::~SLdrWaveBusterMP1() {}

void SLdrWaveBusterMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrWaveBusterMP1::Load(SLdrWaveBusterMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrWaveBusterMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrWaveBusterMP1::DeepCopyTo(const SLdrWaveBusterMP1& from, SLdrWaveBusterMP1& to) {
}

SLdrWaveBusterMP1 SLdrWaveBusterMP1::MakeCopy(const SLdrWaveBusterMP1& from) {
  SLdrWaveBusterMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrWaveBusterMP1);
