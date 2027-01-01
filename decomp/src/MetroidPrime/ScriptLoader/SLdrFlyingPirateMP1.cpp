// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFlyingPirateMP1.hpp"

SLdrFlyingPirateMP1::SLdrFlyingPirateMP1()
: mGunProjectile(CObjectId::Invalid())
, mGunSfx(CObjectId::Invalid())
, mAltProjectile1(CObjectId::Invalid())
, mAltProjectile2(CObjectId::Invalid())
, mParticleGenDesc(CObjectId::Invalid())
, mRagDollSfx1(CObjectId::Invalid())
, mRagDollSfx2(CObjectId::Invalid())
, mParticleGen1(CObjectId::Invalid())
, mParticleGen2(CObjectId::Invalid())
, mParticleGen3(CObjectId::Invalid())
, mKnockBackSfx(CObjectId::Invalid())
, mDeathSfx(CObjectId::Invalid())
, x438_(CObjectId::Invalid())
, x448_(CObjectId::Invalid())
, x458_(CObjectId::Invalid())
, x468_(CObjectId::Invalid())
, x478_(CObjectId::Invalid())
, x488_(CObjectId::Invalid())
, x498_(CObjectId::Invalid())
, x4a8_(CObjectId::Invalid())
, x4b8_(CObjectId::Invalid())
, x4c8_(CObjectId::Invalid())
, x4d8_(CObjectId::Invalid())
, mMaxCoverDistance(2e+01f)
, mHearingDistance(2e+01f)
, mType(0)
, mKnockBackDelay(0.8f)
, mFlyingHeight(4.0f)
, x4fc_(2e+01f)
, x500_(1e+01f)
, x504_(1e+01f)
, x508_(1e+03f)
, mCoverCheckChance(25.0f)
, x510_(0.1f)
, x514_(0.05f)
, mAggressionChance(25.0f)
, x51c_(25.0f)
, mProjectileHomingDistance(8.0f)
, x524_(0.0f) {}

SLdrFlyingPirateMP1::~SLdrFlyingPirateMP1() {}

void SLdrFlyingPirateMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrFlyingPirateMP1::Load(SLdrFlyingPirateMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x77048e14:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0xfab8f340:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0x078a2ada:
      to.mGunProjectile = CObjectId(in);
      break;
    case 0xe2c91e3c:
      to.mGunSfx = CObjectId(in);
      break;
    case 0x6b522682:
      to.mAltProjectile1 = CObjectId(in);
      break;
    case 0xf79dbc8b:
      to.mAltProjectile2 = CObjectId(in);
      break;
    case 0x3ad31b32:
      to.mParticleGenDesc = CObjectId(in);
      break;
    case 0xd4e553a6:
      to.mRagDollSfx1 = CObjectId(in);
      break;
    case 0x83dbc0e9:
      to.mRagDollSfx2 = CObjectId(in);
      break;
    case 0x2343803e:
      to.mParticleGen1 = CObjectId(in);
      break;
    case 0x20fd7e76:
      to.mParticleGen2 = CObjectId(in);
      break;
    case 0x829fc98d:
      to.mParticleGen3 = CObjectId(in);
      break;
    case 0xb8143783:
      to.mKnockBackSfx = CObjectId(in);
      break;
    case 0xfa1b2f82:
      to.mDeathSfx = CObjectId(in);
      break;
    case 0x8dbb8c43:
      SLdrContactDamage_MP1Typedef::Load(to.mGunProjectileDamage, in, context);
      break;
    case 0x82ca252e:
      SLdrContactDamage_MP1Typedef::Load(to.mAltProjectileDamage, in, context);
      break;
    case 0x864fb675:
      SLdrContactDamage_MP1Typedef::Load(to.x410_, in, context);
      break;
    case 0x68a3a33d:
      to.x438_ = CObjectId(in);
      break;
    case 0x06a92615:
      to.x448_ = CObjectId(in);
      break;
    case 0xc52b78cc:
      to.x458_ = CObjectId(in);
      break;
    case 0x27b7fd01:
      to.x468_ = CObjectId(in);
      break;
    case 0xdb5e9dd3:
      to.x478_ = CObjectId(in);
      break;
    case 0x56f4a8da:
      to.x488_ = CObjectId(in);
      break;
    case 0x80e527a5:
      to.x498_ = CObjectId(in);
      break;
    case 0x8b437da9:
      to.x4a8_ = CObjectId(in);
      break;
    case 0x478cafe2:
      to.x4b8_ = CObjectId(in);
      break;
    case 0xf6bc4330:
      to.x4c8_ = CObjectId(in);
      break;
    case 0xeec59f7e:
      to.x4d8_ = CObjectId(in);
      break;
    case 0xc3e4f8b4:
      to.mMaxCoverDistance = in.ReadReal32();
      break;
    case 0xa7175009:
      to.mHearingDistance = in.ReadReal32();
      break;
    case 0x99ef325e:
      to.mType = in.ReadInt32();
      break;
    case 0x698a3257:
      to.mKnockBackDelay = in.ReadReal32();
      break;
    case 0x96658f14:
      to.mFlyingHeight = in.ReadReal32();
      break;
    case 0xa0effa60:
      to.x4fc_ = in.ReadReal32();
      break;
    case 0x4f6c05b7:
      to.x500_ = in.ReadReal32();
      break;
    case 0x06eb2b20:
      to.x504_ = in.ReadReal32();
      break;
    case 0x5a6172dd:
      to.x508_ = in.ReadReal32();
      break;
    case 0xf3d0275e:
      to.mCoverCheckChance = in.ReadReal32();
      break;
    case 0x5f0d2e89:
      to.x510_ = in.ReadReal32();
      break;
    case 0xe1418b6f:
      to.x514_ = in.ReadReal32();
      break;
    case 0x48bf352d:
      to.mAggressionChance = in.ReadReal32();
      break;
    case 0xcc253c17:
      to.x51c_ = in.ReadReal32();
      break;
    case 0x4f2cafb8:
      to.mProjectileHomingDistance = in.ReadReal32();
      break;
    case 0x28a5c4ef:
      to.x524_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFlyingPirateMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x77048e14:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xfab8f340:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x8dbb8c43:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x82ca252e:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x864fb675:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFlyingPirateMP1::DeepCopyTo(const SLdrFlyingPirateMP1& from, SLdrFlyingPirateMP1& to) {
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  to.mGunProjectile = from.mGunProjectile;
  to.mGunSfx = from.mGunSfx;
  to.mAltProjectile1 = from.mAltProjectile1;
  to.mAltProjectile2 = from.mAltProjectile2;
  to.mParticleGenDesc = from.mParticleGenDesc;
  to.mRagDollSfx1 = from.mRagDollSfx1;
  to.mRagDollSfx2 = from.mRagDollSfx2;
  to.mParticleGen1 = from.mParticleGen1;
  to.mParticleGen2 = from.mParticleGen2;
  to.mParticleGen3 = from.mParticleGen3;
  to.mKnockBackSfx = from.mKnockBackSfx;
  to.mDeathSfx = from.mDeathSfx;
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mGunProjectileDamage, to.mGunProjectileDamage);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mAltProjectileDamage, to.mAltProjectileDamage);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.x410_, to.x410_);
  to.x438_ = from.x438_;
  to.x448_ = from.x448_;
  to.x458_ = from.x458_;
  to.x468_ = from.x468_;
  to.x478_ = from.x478_;
  to.x488_ = from.x488_;
  to.x498_ = from.x498_;
  to.x4a8_ = from.x4a8_;
  to.x4b8_ = from.x4b8_;
  to.x4c8_ = from.x4c8_;
  to.x4d8_ = from.x4d8_;
  to.mMaxCoverDistance = from.mMaxCoverDistance;
  to.mHearingDistance = from.mHearingDistance;
  to.mType = from.mType;
  to.mKnockBackDelay = from.mKnockBackDelay;
  to.mFlyingHeight = from.mFlyingHeight;
  to.x4fc_ = from.x4fc_;
  to.x500_ = from.x500_;
  to.x504_ = from.x504_;
  to.x508_ = from.x508_;
  to.mCoverCheckChance = from.mCoverCheckChance;
  to.x510_ = from.x510_;
  to.x514_ = from.x514_;
  to.mAggressionChance = from.mAggressionChance;
  to.x51c_ = from.x51c_;
  to.mProjectileHomingDistance = from.mProjectileHomingDistance;
  to.x524_ = from.x524_;
}

SLdrFlyingPirateMP1 SLdrFlyingPirateMP1::MakeCopy(const SLdrFlyingPirateMP1& from) {
  SLdrFlyingPirateMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrFlyingPirateMP1);
