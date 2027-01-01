// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRelayChoreography.hpp"

SLdrRelayChoreography::SLdrRelayChoreography() {}

SLdrRelayChoreography::~SLdrRelayChoreography() {}

void SLdrRelayChoreography::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRelayChoreography::Load(SLdrRelayChoreography& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrRelayChoreography::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRelayChoreography::DeepCopyTo(const SLdrRelayChoreography& from, SLdrRelayChoreography& to) {
}

SLdrRelayChoreography SLdrRelayChoreography::MakeCopy(const SLdrRelayChoreography& from) {
  SLdrRelayChoreography copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRelayChoreography);
