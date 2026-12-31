// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureLeashBehavior.hpp"

SLdrCreatureLeashBehavior::SLdrCreatureLeashBehavior()
: mFixedDelay(0.0f)
, mTurnThreshold(0.0f)
, x10_(false) {}

SLdrCreatureLeashBehavior::~SLdrCreatureLeashBehavior() {}

void SLdrCreatureLeashBehavior::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureLeashBehavior::Load(SLdrCreatureLeashBehavior& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf0583bb4:
      to.mFixedDelay = in.ReadReal32();
      break;
    case 0x7ea8f300:
      to.mTurnThreshold = in.ReadReal32();
      break;
    case 0xccb3bf1a:
      to.x10_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureLeashBehavior::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureLeashBehavior::DeepCopyTo(const SLdrCreatureLeashBehavior& from, SLdrCreatureLeashBehavior& to) {
  to.mFixedDelay = from.mFixedDelay;
  to.mTurnThreshold = from.mTurnThreshold;
  to.x10_ = from.x10_;
}

SLdrCreatureLeashBehavior SLdrCreatureLeashBehavior::MakeCopy(const SLdrCreatureLeashBehavior& from) {
  SLdrCreatureLeashBehavior copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureLeashBehavior);
