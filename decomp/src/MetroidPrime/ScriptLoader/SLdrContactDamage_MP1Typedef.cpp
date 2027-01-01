// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"

SLdrContactDamage_MP1Typedef::SLdrContactDamage_MP1Typedef()
: x0_(CObjectId::Invalid())
, mWeaponType(9)
, mDamage(0.0f)
, mRadius(0.0f)
, mKnockback(0.0f)
, x20_(1.0f)
, x24_(true) {}

SLdrContactDamage_MP1Typedef::~SLdrContactDamage_MP1Typedef() {}

void SLdrContactDamage_MP1Typedef::Load(SLdrContactDamage_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x373ae493:
      to.x0_ = CObjectId(in);
      break;
    case 0x6e9e14b9:
      to.mWeaponType = in.ReadInt32();
      break;
    case 0xfb168838:
      to.mDamage = in.ReadReal32();
      break;
    case 0xdfe4992d:
      to.mRadius = in.ReadReal32();
      break;
    case 0x994e918c:
      to.mKnockback = in.ReadReal32();
      break;
    case 0xff1a5686:
      to.x20_ = in.ReadReal32();
      break;
    case 0x34e83b40:
      to.x24_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrContactDamage_MP1Typedef::DeepCopyTo(const SLdrContactDamage_MP1Typedef& from, SLdrContactDamage_MP1Typedef& to) {
  to.x0_ = from.x0_;
  to.mWeaponType = from.mWeaponType;
  to.mDamage = from.mDamage;
  to.mRadius = from.mRadius;
  to.mKnockback = from.mKnockback;
  to.x20_ = from.x20_;
  to.x24_ = from.x24_;
}

SLdrContactDamage_MP1Typedef SLdrContactDamage_MP1Typedef::MakeCopy(const SLdrContactDamage_MP1Typedef& from) {
  SLdrContactDamage_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
