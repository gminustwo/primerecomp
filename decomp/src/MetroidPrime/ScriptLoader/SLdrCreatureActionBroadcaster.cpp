// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureActionBroadcaster.hpp"

SLdrCreatureActionBroadcaster::SLdrCreatureActionBroadcaster() {}

SLdrCreatureActionBroadcaster::~SLdrCreatureActionBroadcaster() {}

void SLdrCreatureActionBroadcaster::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureActionBroadcaster::Load(SLdrCreatureActionBroadcaster& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrCreatureActionBroadcaster::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureActionBroadcaster::DeepCopyTo(const SLdrCreatureActionBroadcaster& from, SLdrCreatureActionBroadcaster& to) {
}

SLdrCreatureActionBroadcaster SLdrCreatureActionBroadcaster::MakeCopy(const SLdrCreatureActionBroadcaster& from) {
  SLdrCreatureActionBroadcaster copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureActionBroadcaster);
