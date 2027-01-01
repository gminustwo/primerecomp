// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSpacePirateMP1.hpp"

SLdrSpacePirateMP1::SLdrSpacePirateMP1()
: mProjectile(CObjectId::Invalid())
, mSoundProjectile(CObjectId::Invalid())
, mKneelAttackShot(CObjectId::Invalid())
, mSoundImpact(CObjectId::Invalid())
, mSoundAlert(CObjectId::Invalid())
, mSoundHurled(CObjectId::Invalid())
, mSoundDeath(CObjectId::Invalid())
, mAggressionCheck(1e+01f)
, mCoverCheck(5e+01f)
, mSearchRadius(2e+01f)
, mFallBackCheck(2e+01f)
, mFallBackRadius(1e+01f)
, mHearingRadius(2e+01f)
, mFlags(0)
, mKneelAttackChance(1e+01f)
, mDodgeCheck(8e+01f)
, mAverageNextShotTime(0.1f)
, mNextShotTimeVariation(0.05f)
, mGunTrackDelay(1.0f)
, mFirstBurstCount(0)
, mCloakOpacity(0.1f)
, mMaxCloakOpacity(0.75f)
, mDodgeDelayTimeMin(5.0f)
, mDodgeDelayTimeMax(1e+01f)
, x42c_(0.2f)
, mAvoidDistance(1e+01f)
, x434_(false)
, x435_(false) {}

SLdrSpacePirateMP1::~SLdrSpacePirateMP1() {}

void SLdrSpacePirateMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSpacePirateMP1::Load(SLdrSpacePirateMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd0b42b7d:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0x1d6a17f1:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0x0f67692a:
      to.mProjectile = CObjectId(in);
      break;
    case 0x691a52eb:
      to.mSoundProjectile = CObjectId(in);
      break;
    case 0x3aa6b531:
      to.mKneelAttackShot = CObjectId(in);
      break;
    case 0x79bdfbde:
      to.mSoundImpact = CObjectId(in);
      break;
    case 0x5fba9a1a:
      to.mSoundAlert = CObjectId(in);
      break;
    case 0x659eb43a:
      to.mSoundHurled = CObjectId(in);
      break;
    case 0xa5aebf4e:
      to.mSoundDeath = CObjectId(in);
      break;
    case 0x38744ab6:
      SLdrContactDamage_MP1Typedef::Load(to.mProjectileDamage, in, context);
      break;
    case 0x84f96162:
      SLdrContactDamage_MP1Typedef::Load(to.mBladeDamage, in, context);
      break;
    case 0xfb94ab13:
      SLdrContactDamage_MP1Typedef::Load(to.mKneelAttackDamage, in, context);
      break;
    case 0x046c7781:
      to.mAggressionCheck = in.ReadReal32();
      break;
    case 0x493f2ca3:
      to.mCoverCheck = in.ReadReal32();
      break;
    case 0x500cab9d:
      to.mSearchRadius = in.ReadReal32();
      break;
    case 0x24f15f3a:
      to.mFallBackCheck = in.ReadReal32();
      break;
    case 0x5c45afb2:
      to.mFallBackRadius = in.ReadReal32();
      break;
    case 0x39226a36:
      to.mHearingRadius = in.ReadReal32();
      break;
    case 0xca1ec427:
      to.mFlags = in.ReadInt32();
      break;
    case 0xf4e3245e:
      to.mKneelAttackChance = in.ReadReal32();
      break;
    case 0x4c796a91:
      to.mDodgeCheck = in.ReadReal32();
      break;
    case 0x3115d234:
      to.mAverageNextShotTime = in.ReadReal32();
      break;
    case 0xece979d7:
      to.mNextShotTimeVariation = in.ReadReal32();
      break;
    case 0xbc8a7c0f:
      to.mGunTrackDelay = in.ReadReal32();
      break;
    case 0xe7f1ef6b:
      to.mFirstBurstCount = in.ReadInt32();
      break;
    case 0x0d20b83e:
      to.mCloakOpacity = in.ReadReal32();
      break;
    case 0xf262433b:
      to.mMaxCloakOpacity = in.ReadReal32();
      break;
    case 0x856b2f49:
      to.mDodgeDelayTimeMin = in.ReadReal32();
      break;
    case 0xe846923f:
      to.mDodgeDelayTimeMax = in.ReadReal32();
      break;
    case 0xf044a233:
      to.x42c_ = in.ReadReal32();
      break;
    case 0x199136e0:
      to.mAvoidDistance = in.ReadReal32();
      break;
    case 0x8d003156:
      to.x434_ = in.ReadBool();
      break;
    case 0x18ae2686:
      to.x435_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSpacePirateMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd0b42b7d:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x1d6a17f1:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x38744ab6:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x84f96162:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xfb94ab13:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrSpacePirateMP1::DeepCopyTo(const SLdrSpacePirateMP1& from, SLdrSpacePirateMP1& to) {
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  to.mProjectile = from.mProjectile;
  to.mSoundProjectile = from.mSoundProjectile;
  to.mKneelAttackShot = from.mKneelAttackShot;
  to.mSoundImpact = from.mSoundImpact;
  to.mSoundAlert = from.mSoundAlert;
  to.mSoundHurled = from.mSoundHurled;
  to.mSoundDeath = from.mSoundDeath;
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mProjectileDamage, to.mProjectileDamage);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mBladeDamage, to.mBladeDamage);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mKneelAttackDamage, to.mKneelAttackDamage);
  to.mAggressionCheck = from.mAggressionCheck;
  to.mCoverCheck = from.mCoverCheck;
  to.mSearchRadius = from.mSearchRadius;
  to.mFallBackCheck = from.mFallBackCheck;
  to.mFallBackRadius = from.mFallBackRadius;
  to.mHearingRadius = from.mHearingRadius;
  to.mFlags = from.mFlags;
  to.mKneelAttackChance = from.mKneelAttackChance;
  to.mDodgeCheck = from.mDodgeCheck;
  to.mAverageNextShotTime = from.mAverageNextShotTime;
  to.mNextShotTimeVariation = from.mNextShotTimeVariation;
  to.mGunTrackDelay = from.mGunTrackDelay;
  to.mFirstBurstCount = from.mFirstBurstCount;
  to.mCloakOpacity = from.mCloakOpacity;
  to.mMaxCloakOpacity = from.mMaxCloakOpacity;
  to.mDodgeDelayTimeMin = from.mDodgeDelayTimeMin;
  to.mDodgeDelayTimeMax = from.mDodgeDelayTimeMax;
  to.x42c_ = from.x42c_;
  to.mAvoidDistance = from.mAvoidDistance;
  to.x434_ = from.x434_;
  to.x435_ = from.x435_;
}

SLdrSpacePirateMP1 SLdrSpacePirateMP1::MakeCopy(const SLdrSpacePirateMP1& from) {
  SLdrSpacePirateMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSpacePirateMP1);
