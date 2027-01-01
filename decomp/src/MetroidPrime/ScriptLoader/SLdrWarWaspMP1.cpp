// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrWarWaspMP1.hpp"

SLdrWarWaspMP1::SLdrWarWaspMP1()
: mProjectileWeapon(CObjectId::Invalid())
, mProjectileVisorParticle(CObjectId::Invalid())
, mProjectileVisorSfx(CObjectId::Invalid())
, mFlavor(0)
, x384_(false) {}

SLdrWarWaspMP1::~SLdrWarWaspMP1() {}

void SLdrWarWaspMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrWarWaspMP1::Load(SLdrWarWaspMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x45be75ec:
      to.mProjectileWeapon = CObjectId(in);
      break;
    case 0xa0c3b16e:
      to.mProjectileVisorParticle = CObjectId(in);
      break;
    case 0xae122192:
      to.mProjectileVisorSfx = CObjectId(in);
      break;
    case 0x0117c3aa:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0x7a1b8a62:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0xee4774f2:
      SLdrContactDamage_MP1Typedef::Load(to.mContactDamage, in, context);
      break;
    case 0x04cab630:
      SLdrContactDamage_MP1Typedef::Load(to.mProjectileDamage, in, context);
      break;
    case 0x46593110:
      to.mFlavor = in.ReadInt32();
      break;
    case 0x8f8cbcf1:
      to.x384_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrWarWaspMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0117c3aa:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x7a1b8a62:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xee4774f2:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x04cab630:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrWarWaspMP1::DeepCopyTo(const SLdrWarWaspMP1& from, SLdrWarWaspMP1& to) {
  to.mProjectileWeapon = from.mProjectileWeapon;
  to.mProjectileVisorParticle = from.mProjectileVisorParticle;
  to.mProjectileVisorSfx = from.mProjectileVisorSfx;
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mContactDamage, to.mContactDamage);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mProjectileDamage, to.mProjectileDamage);
  to.mFlavor = from.mFlavor;
  to.x384_ = from.x384_;
}

SLdrWarWaspMP1 SLdrWarWaspMP1::MakeCopy(const SLdrWarWaspMP1& from) {
  SLdrWarWaspMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrWarWaspMP1);
