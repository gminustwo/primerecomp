// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreaturePatrolBehavior.hpp"

SLdrCreaturePatrolBehavior::SLdrCreaturePatrolBehavior()
: x8_(1.0f)
, mLocomotionAnimation(ELdrLocomotionAnimation(1))
, x10_(2.0f)
, x14_(1e+01f)
, x18_(5.0f)
, x1c_(3.0f)
, x20_(2.0f)
, x24_(5e+01f)
, x28_(false)
, x29_(true)
, x2a_(false)
, x2b_(true)
, x2c_(false) {}

SLdrCreaturePatrolBehavior::~SLdrCreaturePatrolBehavior() {}

void SLdrCreaturePatrolBehavior::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreaturePatrolBehavior::Load(SLdrCreaturePatrolBehavior& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8695806c:
      to.x8_ = in.ReadReal32();
      break;
    case 0x2125b088:
      to.mLocomotionAnimation = LdrToEnum_LocomotionAnimation(in);
      break;
    case 0xc5f67b21:
      to.x10_ = in.ReadReal32();
      break;
    case 0x45c47ba3:
      to.x14_ = in.ReadReal32();
      break;
    case 0x0cdf452e:
      to.x18_ = in.ReadReal32();
      break;
    case 0x429a5570:
      to.x1c_ = in.ReadReal32();
      break;
    case 0x07e17b34:
      to.x20_ = in.ReadReal32();
      break;
    case 0x13eb6918:
      to.x24_ = in.ReadReal32();
      break;
    case 0x35386a23:
      to.x28_ = in.ReadBool();
      break;
    case 0x75780f94:
      to.x29_ = in.ReadBool();
      break;
    case 0x598d81ae:
      to.x2a_ = in.ReadBool();
      break;
    case 0x1eb7cb41:
      to.x2b_ = in.ReadBool();
      break;
    case 0x49c86555:
      to.x2c_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreaturePatrolBehavior::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreaturePatrolBehavior::DeepCopyTo(const SLdrCreaturePatrolBehavior& from, SLdrCreaturePatrolBehavior& to) {
  to.x8_ = from.x8_;
  to.mLocomotionAnimation = from.mLocomotionAnimation;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
  to.x20_ = from.x20_;
  to.x24_ = from.x24_;
  to.x28_ = from.x28_;
  to.x29_ = from.x29_;
  to.x2a_ = from.x2a_;
  to.x2b_ = from.x2b_;
  to.x2c_ = from.x2c_;
}

SLdrCreaturePatrolBehavior SLdrCreaturePatrolBehavior::MakeCopy(const SLdrCreaturePatrolBehavior& from) {
  SLdrCreaturePatrolBehavior copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreaturePatrolBehavior);
