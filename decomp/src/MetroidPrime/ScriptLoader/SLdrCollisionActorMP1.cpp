// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCollisionActorMP1.hpp"

SLdrCollisionActorMP1::SLdrCollisionActorMP1() {}

SLdrCollisionActorMP1::~SLdrCollisionActorMP1() {}

void SLdrCollisionActorMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCollisionActorMP1::Load(SLdrCollisionActorMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrCollisionActorMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCollisionActorMP1::DeepCopyTo(const SLdrCollisionActorMP1& from, SLdrCollisionActorMP1& to) {
}

SLdrCollisionActorMP1 SLdrCollisionActorMP1::MakeCopy(const SLdrCollisionActorMP1& from) {
  SLdrCollisionActorMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCollisionActorMP1);
