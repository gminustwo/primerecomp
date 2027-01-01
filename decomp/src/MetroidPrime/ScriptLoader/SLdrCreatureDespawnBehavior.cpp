// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureDespawnBehavior.hpp"

SLdrCreatureDespawnBehavior::SLdrCreatureDespawnBehavior()
: x8_(false)
, x9_(false) {}

SLdrCreatureDespawnBehavior::~SLdrCreatureDespawnBehavior() {}

void SLdrCreatureDespawnBehavior::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureDespawnBehavior::Load(SLdrCreatureDespawnBehavior& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x663859a9:
      to.x8_ = in.ReadBool();
      break;
    case 0x9859f6ad:
      to.x9_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureDespawnBehavior::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureDespawnBehavior::DeepCopyTo(const SLdrCreatureDespawnBehavior& from, SLdrCreatureDespawnBehavior& to) {
  to.x8_ = from.x8_;
  to.x9_ = from.x9_;
}

SLdrCreatureDespawnBehavior SLdrCreatureDespawnBehavior::MakeCopy(const SLdrCreatureDespawnBehavior& from) {
  SLdrCreatureDespawnBehavior copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureDespawnBehavior);
