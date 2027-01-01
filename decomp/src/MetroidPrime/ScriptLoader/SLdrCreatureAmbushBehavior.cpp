// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureAmbushBehavior.hpp"

SLdrCreatureAmbushBehavior::SLdrCreatureAmbushBehavior()
: x8_(15.0f)
, xc_(2e+01f)
, x10_(25.0f) {}

SLdrCreatureAmbushBehavior::~SLdrCreatureAmbushBehavior() {}

void SLdrCreatureAmbushBehavior::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureAmbushBehavior::Load(SLdrCreatureAmbushBehavior& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7ddaec3d:
      to.x8_ = in.ReadReal32();
      break;
    case 0x7f4c82ee:
      to.xc_ = in.ReadReal32();
      break;
    case 0x2cc35ee6:
      to.x10_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureAmbushBehavior::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureAmbushBehavior::DeepCopyTo(const SLdrCreatureAmbushBehavior& from, SLdrCreatureAmbushBehavior& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
}

SLdrCreatureAmbushBehavior SLdrCreatureAmbushBehavior::MakeCopy(const SLdrCreatureAmbushBehavior& from) {
  SLdrCreatureAmbushBehavior copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureAmbushBehavior);
