// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrIcePQAttack_MP1Typedef.hpp"

SLdrIcePQAttack_MP1Typedef::SLdrIcePQAttack_MP1Typedef()
: x8c_(CObjectId::Invalid())
, x170_(CObjectId::Invalid())
, x180_(0.0f) {}

SLdrIcePQAttack_MP1Typedef::~SLdrIcePQAttack_MP1Typedef() {}

void SLdrIcePQAttack_MP1Typedef::Load(SLdrIcePQAttack_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x336ca0cf:
      SLdrIntroBossAttack_MP1Typedef::Load(to.mIntroBossAttack, in, context);
      break;
    case 0x65fd6137:
      to.x8c_ = CObjectId(in);
      break;
    case 0x38d1ec36:
      SLdrContactDamage_MP1Typedef::Load(to.x9c_, in, context);
      break;
    case 0x0d0e3482:
      SLdrSecondaryEffect_MP1Typedef::Load(to.mSecondaryEffect, in, context);
      break;
    case 0xf7ed1bba:
      SLdrContactDamage_MP1Typedef::Load(to.x148_, in, context);
      break;
    case 0x5d9bd2fe:
      to.x170_ = CObjectId(in);
      break;
    case 0x23ed67c3:
      to.x180_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrIcePQAttack_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x336ca0cf:
      size += SLdrIntroBossAttack_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x38d1ec36:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x0d0e3482:
      size += SLdrSecondaryEffect_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xf7ed1bba:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrIcePQAttack_MP1Typedef::DeepCopyTo(const SLdrIcePQAttack_MP1Typedef& from, SLdrIcePQAttack_MP1Typedef& to) {
  SLdrIntroBossAttack_MP1Typedef::DeepCopyTo(from.mIntroBossAttack, to.mIntroBossAttack);
  to.x8c_ = from.x8c_;
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.x9c_, to.x9c_);
  SLdrSecondaryEffect_MP1Typedef::DeepCopyTo(from.mSecondaryEffect, to.mSecondaryEffect);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.x148_, to.x148_);
  to.x170_ = from.x170_;
  to.x180_ = from.x180_;
}

SLdrIcePQAttack_MP1Typedef SLdrIcePQAttack_MP1Typedef::MakeCopy(const SLdrIcePQAttack_MP1Typedef& from) {
  SLdrIcePQAttack_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
