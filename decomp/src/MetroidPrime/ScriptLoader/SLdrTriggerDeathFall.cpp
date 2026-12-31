// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTriggerDeathFall.hpp"

SLdrTriggerDeathFall::SLdrTriggerDeathFall() {}

SLdrTriggerDeathFall::~SLdrTriggerDeathFall() {}

void SLdrTriggerDeathFall::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrTriggerDeathFall::Load(SLdrTriggerDeathFall& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrTriggerDeathFall::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTriggerDeathFall::DeepCopyTo(const SLdrTriggerDeathFall& from, SLdrTriggerDeathFall& to) {
}

SLdrTriggerDeathFall SLdrTriggerDeathFall::MakeCopy(const SLdrTriggerDeathFall& from) {
  SLdrTriggerDeathFall copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrTriggerDeathFall);
