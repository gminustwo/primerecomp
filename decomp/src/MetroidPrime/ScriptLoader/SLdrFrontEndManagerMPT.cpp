// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFrontEndManagerMPT.hpp"

SLdrFrontEndManagerMPT::SLdrFrontEndManagerMPT() {}

SLdrFrontEndManagerMPT::~SLdrFrontEndManagerMPT() {}

void SLdrFrontEndManagerMPT::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrFrontEndManagerMPT::Load(SLdrFrontEndManagerMPT& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrFrontEndManagerMPT::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFrontEndManagerMPT::DeepCopyTo(const SLdrFrontEndManagerMPT& from, SLdrFrontEndManagerMPT& to) {
}

SLdrFrontEndManagerMPT SLdrFrontEndManagerMPT::MakeCopy(const SLdrFrontEndManagerMPT& from) {
  SLdrFrontEndManagerMPT copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrFrontEndManagerMPT);
