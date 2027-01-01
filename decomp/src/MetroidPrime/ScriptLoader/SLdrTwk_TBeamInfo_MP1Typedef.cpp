// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTwk_TBeamInfo_MP1Typedef.hpp"

SLdrTwk_TBeamInfo_MP1Typedef::SLdrTwk_TBeamInfo_MP1Typedef()
: mCoolDown(0.2f) {}

SLdrTwk_TBeamInfo_MP1Typedef::~SLdrTwk_TBeamInfo_MP1Typedef() {}

void SLdrTwk_TBeamInfo_MP1Typedef::Load(SLdrTwk_TBeamInfo_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x72bd468f:
      SLdrTwk_TWeaponDamage_MP1Typedef::Load(to.mTwk_TWeaponDamage, in, context);
      break;
    case 0x97718aa2:
      to.mCoolDown = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTwk_TBeamInfo_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x72bd468f:
      size += SLdrTwk_TWeaponDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTwk_TBeamInfo_MP1Typedef::DeepCopyTo(const SLdrTwk_TBeamInfo_MP1Typedef& from, SLdrTwk_TBeamInfo_MP1Typedef& to) {
  SLdrTwk_TWeaponDamage_MP1Typedef::DeepCopyTo(from.mTwk_TWeaponDamage, to.mTwk_TWeaponDamage);
  to.mCoolDown = from.mCoolDown;
}

SLdrTwk_TBeamInfo_MP1Typedef SLdrTwk_TBeamInfo_MP1Typedef::MakeCopy(const SLdrTwk_TBeamInfo_MP1Typedef& from) {
  SLdrTwk_TBeamInfo_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
