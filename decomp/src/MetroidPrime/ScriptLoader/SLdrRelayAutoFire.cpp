// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRelayAutoFire.hpp"

SLdrRelayAutoFire::SLdrRelayAutoFire() {}

SLdrRelayAutoFire::~SLdrRelayAutoFire() {}

void SLdrRelayAutoFire::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRelayAutoFire::Load(SLdrRelayAutoFire& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrRelayAutoFire::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRelayAutoFire::DeepCopyTo(const SLdrRelayAutoFire& from, SLdrRelayAutoFire& to) {
}

SLdrRelayAutoFire SLdrRelayAutoFire::MakeCopy(const SLdrRelayAutoFire& from) {
  SLdrRelayAutoFire copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRelayAutoFire);
