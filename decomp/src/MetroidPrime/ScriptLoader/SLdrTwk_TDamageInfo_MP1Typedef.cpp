// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTwk_TDamageInfo_MP1Typedef.hpp"

SLdrTwk_TDamageInfo_MP1Typedef::SLdrTwk_TDamageInfo_MP1Typedef()
: mWeaponType(0)
, mDamage(1e+01f)
, mRadiusDamage(5.0f)
, mRadius(1.0f)
, mKnockback(1.0f) {}

SLdrTwk_TDamageInfo_MP1Typedef::~SLdrTwk_TDamageInfo_MP1Typedef() {}

void SLdrTwk_TDamageInfo_MP1Typedef::Load(SLdrTwk_TDamageInfo_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3d8ab505:
      to.mWeaponType = in.ReadInt32();
      break;
    case 0x349f1311:
      to.mDamage = in.ReadReal32();
      break;
    case 0x7a60505b:
      to.mRadiusDamage = in.ReadReal32();
      break;
    case 0xb573974a:
      to.mRadius = in.ReadReal32();
      break;
    case 0xba73cc9e:
      to.mKnockback = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTwk_TDamageInfo_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTwk_TDamageInfo_MP1Typedef::DeepCopyTo(const SLdrTwk_TDamageInfo_MP1Typedef& from, SLdrTwk_TDamageInfo_MP1Typedef& to) {
  to.mWeaponType = from.mWeaponType;
  to.mDamage = from.mDamage;
  to.mRadiusDamage = from.mRadiusDamage;
  to.mRadius = from.mRadius;
  to.mKnockback = from.mKnockback;
}

SLdrTwk_TDamageInfo_MP1Typedef SLdrTwk_TDamageInfo_MP1Typedef::MakeCopy(const SLdrTwk_TDamageInfo_MP1Typedef& from) {
  SLdrTwk_TDamageInfo_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
