// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureCollisionAvoidance.hpp"

SLdrCreatureCollisionAvoidance::SLdrCreatureCollisionAvoidance()
: x8_(0.25f)
, xc_(0)
, x10_(true)
, x11_(true) {}

SLdrCreatureCollisionAvoidance::~SLdrCreatureCollisionAvoidance() {}

void SLdrCreatureCollisionAvoidance::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureCollisionAvoidance::Load(SLdrCreatureCollisionAvoidance& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xff29a164:
      to.x8_ = in.ReadReal32();
      break;
    case 0x4d270190:
      to.xc_ = in.ReadUint32();
      break;
    case 0xe353cd11:
      to.x10_ = in.ReadBool();
      break;
    case 0x619e2c95:
      to.x11_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureCollisionAvoidance::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureCollisionAvoidance::DeepCopyTo(const SLdrCreatureCollisionAvoidance& from, SLdrCreatureCollisionAvoidance& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x11_ = from.x11_;
}

SLdrCreatureCollisionAvoidance SLdrCreatureCollisionAvoidance::MakeCopy(const SLdrCreatureCollisionAvoidance& from) {
  SLdrCreatureCollisionAvoidance copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureCollisionAvoidance);
