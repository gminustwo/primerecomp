// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCollisionBehaviors.hpp"

SLdrCollisionBehaviors::SLdrCollisionBehaviors()
: x0_(false)
, x1_(false)
, x2_(false)
, x3_(false)
, x4_(false)
, x5_(false)
, x6_(false)
, x7_(false)
, x8_(false)
, x9_(false)
, xa_(false)
, xb_(false)
, xc_(false)
, xd_(false) {}

SLdrCollisionBehaviors::~SLdrCollisionBehaviors() {}

void SLdrCollisionBehaviors::Load(SLdrCollisionBehaviors& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa72da312:
      to.x0_ = in.ReadBool();
      break;
    case 0x0e4d9876:
      to.x1_ = in.ReadBool();
      break;
    case 0x12e19d40:
      to.x2_ = in.ReadBool();
      break;
    case 0x55f09a90:
      to.x3_ = in.ReadBool();
      break;
    case 0x12f2f087:
      to.x4_ = in.ReadBool();
      break;
    case 0xe0a3d9f4:
      to.x5_ = in.ReadBool();
      break;
    case 0xc4cd40ab:
      to.x6_ = in.ReadBool();
      break;
    case 0xe6af4acd:
      to.x7_ = in.ReadBool();
      break;
    case 0xf2c25dd7:
      to.x8_ = in.ReadBool();
      break;
    case 0x77952ae8:
      to.x9_ = in.ReadBool();
      break;
    case 0x85e73197:
      to.xa_ = in.ReadBool();
      break;
    case 0xa86cb670:
      to.xb_ = in.ReadBool();
      break;
    case 0x3cb65a39:
      to.xc_ = in.ReadBool();
      break;
    case 0x6a6b6b3c:
      to.xd_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCollisionBehaviors::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCollisionBehaviors::DeepCopyTo(const SLdrCollisionBehaviors& from, SLdrCollisionBehaviors& to) {
  to.x0_ = from.x0_;
  to.x1_ = from.x1_;
  to.x2_ = from.x2_;
  to.x3_ = from.x3_;
  to.x4_ = from.x4_;
  to.x5_ = from.x5_;
  to.x6_ = from.x6_;
  to.x7_ = from.x7_;
  to.x8_ = from.x8_;
  to.x9_ = from.x9_;
  to.xa_ = from.xa_;
  to.xb_ = from.xb_;
  to.xc_ = from.xc_;
  to.xd_ = from.xd_;
}

SLdrCollisionBehaviors SLdrCollisionBehaviors::MakeCopy(const SLdrCollisionBehaviors& from) {
  SLdrCollisionBehaviors copy;
  DeepCopyTo(from, copy);
  return copy;
}
