// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureWaitAtPositionBehavior.hpp"

SLdrCreatureWaitAtPositionBehavior::SLdrCreatureWaitAtPositionBehavior()
: x8_(3e+01f)
, xc_(15.0f)
, x10_(1.0f) {}

SLdrCreatureWaitAtPositionBehavior::~SLdrCreatureWaitAtPositionBehavior() {}

void SLdrCreatureWaitAtPositionBehavior::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureWaitAtPositionBehavior::Load(SLdrCreatureWaitAtPositionBehavior& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x86589606:
      to.x8_ = in.ReadReal32();
      break;
    case 0x64d6f399:
      to.xc_ = in.ReadReal32();
      break;
    case 0x6f556f55:
      to.x10_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureWaitAtPositionBehavior::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureWaitAtPositionBehavior::DeepCopyTo(const SLdrCreatureWaitAtPositionBehavior& from, SLdrCreatureWaitAtPositionBehavior& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
}

SLdrCreatureWaitAtPositionBehavior SLdrCreatureWaitAtPositionBehavior::MakeCopy(const SLdrCreatureWaitAtPositionBehavior& from) {
  SLdrCreatureWaitAtPositionBehavior copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureWaitAtPositionBehavior);
