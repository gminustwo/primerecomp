// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCollisionOrientations.hpp"

SLdrCollisionOrientations::SLdrCollisionOrientations()
: x0_(true)
, x1_(true)
, x2_(true) {}

SLdrCollisionOrientations::~SLdrCollisionOrientations() {}

void SLdrCollisionOrientations::Load(SLdrCollisionOrientations& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xbbc1a4cd:
      to.x0_ = in.ReadBool();
      break;
    case 0x4ae4c042:
      to.x1_ = in.ReadBool();
      break;
    case 0xd146b682:
      to.x2_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCollisionOrientations::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCollisionOrientations::DeepCopyTo(const SLdrCollisionOrientations& from, SLdrCollisionOrientations& to) {
  to.x0_ = from.x0_;
  to.x1_ = from.x1_;
  to.x2_ = from.x2_;
}

SLdrCollisionOrientations SLdrCollisionOrientations::MakeCopy(const SLdrCollisionOrientations& from) {
  SLdrCollisionOrientations copy;
  DeepCopyTo(from, copy);
  return copy;
}
