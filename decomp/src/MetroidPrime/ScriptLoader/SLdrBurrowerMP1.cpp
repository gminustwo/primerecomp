// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrBurrowerMP1.hpp"

SLdrBurrowerMP1::SLdrBurrowerMP1()
: mJumpParticle(CObjectId::Invalid())
, mTrailParticle(CObjectId::Invalid())
, mProjectile(CObjectId::Invalid())
, mVisorParticle(CObjectId::Invalid())
, mVisorSfx(CObjectId::Invalid())
, mDeathExplosionParticle(CObjectId::Invalid()) {}

SLdrBurrowerMP1::~SLdrBurrowerMP1() {}

void SLdrBurrowerMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrBurrowerMP1::Load(SLdrBurrowerMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x97328669:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0xfec34633:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0x16923ccc:
      to.mJumpParticle = CObjectId(in);
      break;
    case 0x501c3c7c:
      to.mTrailParticle = CObjectId(in);
      break;
    case 0xe830c59f:
      to.mProjectile = CObjectId(in);
      break;
    case 0x6694cd36:
      to.mVisorParticle = CObjectId(in);
      break;
    case 0x616e37b7:
      to.mVisorSfx = CObjectId(in);
      break;
    case 0x8f72b975:
      to.mDeathExplosionParticle = CObjectId(in);
      break;
    case 0xc9540e74:
      SLdrContactDamage_MP1Typedef::Load(to.mProjectileDamage, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrBurrowerMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x97328669:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xfec34633:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xc9540e74:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrBurrowerMP1::DeepCopyTo(const SLdrBurrowerMP1& from, SLdrBurrowerMP1& to) {
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  to.mJumpParticle = from.mJumpParticle;
  to.mTrailParticle = from.mTrailParticle;
  to.mProjectile = from.mProjectile;
  to.mVisorParticle = from.mVisorParticle;
  to.mVisorSfx = from.mVisorSfx;
  to.mDeathExplosionParticle = from.mDeathExplosionParticle;
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mProjectileDamage, to.mProjectileDamage);
}

SLdrBurrowerMP1 SLdrBurrowerMP1::MakeCopy(const SLdrBurrowerMP1& from) {
  SLdrBurrowerMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrBurrowerMP1);
