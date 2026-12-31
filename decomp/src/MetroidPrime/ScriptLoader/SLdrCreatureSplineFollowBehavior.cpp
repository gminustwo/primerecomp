// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureSplineFollowBehavior.hpp"

SLdrCreatureSplineFollowBehavior::SLdrCreatureSplineFollowBehavior() {}

SLdrCreatureSplineFollowBehavior::~SLdrCreatureSplineFollowBehavior() {}

void SLdrCreatureSplineFollowBehavior::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureSplineFollowBehavior::Load(SLdrCreatureSplineFollowBehavior& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrCreatureSplineFollowBehavior::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureSplineFollowBehavior::DeepCopyTo(const SLdrCreatureSplineFollowBehavior& from, SLdrCreatureSplineFollowBehavior& to) {
}

SLdrCreatureSplineFollowBehavior SLdrCreatureSplineFollowBehavior::MakeCopy(const SLdrCreatureSplineFollowBehavior& from) {
  SLdrCreatureSplineFollowBehavior copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureSplineFollowBehavior);
