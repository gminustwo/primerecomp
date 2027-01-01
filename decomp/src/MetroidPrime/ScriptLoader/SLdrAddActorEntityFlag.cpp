// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAddActorEntityFlag.hpp"

SLdrAddActorEntityFlag::SLdrAddActorEntityFlag() {}

SLdrAddActorEntityFlag::~SLdrAddActorEntityFlag() {}

void SLdrAddActorEntityFlag::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAddActorEntityFlag::Load(SLdrAddActorEntityFlag& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrAddActorEntityFlag::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAddActorEntityFlag::DeepCopyTo(const SLdrAddActorEntityFlag& from, SLdrAddActorEntityFlag& to) {
}

SLdrAddActorEntityFlag SLdrAddActorEntityFlag::MakeCopy(const SLdrAddActorEntityFlag& from) {
  SLdrAddActorEntityFlag copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAddActorEntityFlag);
