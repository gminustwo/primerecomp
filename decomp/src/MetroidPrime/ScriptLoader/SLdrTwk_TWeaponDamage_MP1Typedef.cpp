// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTwk_TWeaponDamage_MP1Typedef.hpp"

SLdrTwk_TWeaponDamage_MP1Typedef::SLdrTwk_TWeaponDamage_MP1Typedef() {}

SLdrTwk_TWeaponDamage_MP1Typedef::~SLdrTwk_TWeaponDamage_MP1Typedef() {}

void SLdrTwk_TWeaponDamage_MP1Typedef::Load(SLdrTwk_TWeaponDamage_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x622e85e5:
      SLdrTwk_TDamageInfo_MP1Typedef::Load(to.mNormal, in, context);
      break;
    case 0x461f80a8:
      SLdrTwk_TDamageInfo_MP1Typedef::Load(to.mCharged, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTwk_TWeaponDamage_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x622e85e5:
      size += SLdrTwk_TDamageInfo_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x461f80a8:
      size += SLdrTwk_TDamageInfo_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTwk_TWeaponDamage_MP1Typedef::DeepCopyTo(const SLdrTwk_TWeaponDamage_MP1Typedef& from, SLdrTwk_TWeaponDamage_MP1Typedef& to) {
  SLdrTwk_TDamageInfo_MP1Typedef::DeepCopyTo(from.mNormal, to.mNormal);
  SLdrTwk_TDamageInfo_MP1Typedef::DeepCopyTo(from.mCharged, to.mCharged);
}

SLdrTwk_TWeaponDamage_MP1Typedef SLdrTwk_TWeaponDamage_MP1Typedef::MakeCopy(const SLdrTwk_TWeaponDamage_MP1Typedef& from) {
  SLdrTwk_TWeaponDamage_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
