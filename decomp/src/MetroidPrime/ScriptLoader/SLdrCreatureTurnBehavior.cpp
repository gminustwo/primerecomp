// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureTurnBehavior.hpp"

SLdrCreatureTurnBehavior::SLdrCreatureTurnBehavior()
: x8_(3e+01f) {}

SLdrCreatureTurnBehavior::~SLdrCreatureTurnBehavior() {}

void SLdrCreatureTurnBehavior::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureTurnBehavior::Load(SLdrCreatureTurnBehavior& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x92594ffb:
      to.x8_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureTurnBehavior::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureTurnBehavior::DeepCopyTo(const SLdrCreatureTurnBehavior& from, SLdrCreatureTurnBehavior& to) {
  to.x8_ = from.x8_;
}

SLdrCreatureTurnBehavior SLdrCreatureTurnBehavior::MakeCopy(const SLdrCreatureTurnBehavior& from) {
  SLdrCreatureTurnBehavior copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureTurnBehavior);
