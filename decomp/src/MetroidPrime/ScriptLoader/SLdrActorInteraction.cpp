// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrActorInteraction.hpp"

SLdrActorInteraction::SLdrActorInteraction() {}

SLdrActorInteraction::~SLdrActorInteraction() {}

void SLdrActorInteraction::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrActorInteraction::Load(SLdrActorInteraction& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrActorInteraction::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrActorInteraction::DeepCopyTo(const SLdrActorInteraction& from, SLdrActorInteraction& to) {
}

SLdrActorInteraction SLdrActorInteraction::MakeCopy(const SLdrActorInteraction& from) {
  SLdrActorInteraction copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrActorInteraction);
