// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureTargetable.hpp"

SLdrCreatureTargetable::SLdrCreatureTargetable() {}

SLdrCreatureTargetable::~SLdrCreatureTargetable() {}

void SLdrCreatureTargetable::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureTargetable::Load(SLdrCreatureTargetable& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrCreatureTargetable::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureTargetable::DeepCopyTo(const SLdrCreatureTargetable& from, SLdrCreatureTargetable& to) {
}

SLdrCreatureTargetable SLdrCreatureTargetable::MakeCopy(const SLdrCreatureTargetable& from) {
  SLdrCreatureTargetable copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureTargetable);
