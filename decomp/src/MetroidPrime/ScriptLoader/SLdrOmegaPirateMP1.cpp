// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrOmegaPirateMP1.hpp"

SLdrOmegaPirateMP1::SLdrOmegaPirateMP1()
: mEnergyAbsorbParticleDescId(CObjectId::Invalid())
, mEnergyAbsorbSfxId(CObjectId::Invalid())
, mLauncherParticleGenDescId(CObjectId::Invalid())
, mLauncherSfxId(CObjectId::Invalid())
, mGrenadeModelId(CObjectId::Invalid())
, mGrenadeElementGenDescId1(CObjectId::Invalid())
, mGrenadeElementGenDescId2(CObjectId::Invalid())
, mGrenadeElementGenDescId3(CObjectId::Invalid())
, mGrenadeElementGenDescId4(CObjectId::Invalid())
, mGrenadeBounceSfxId(CObjectId::Invalid())
, mGrenadeExplodeSfxId(CObjectId::Invalid())
, mShockwaveParticleDescId(CObjectId::Invalid())
, mShockwaveElectrocuteSfxId(CObjectId::Invalid())
, x410_(CObjectId::Invalid())
, x420_(CObjectId::Invalid())
, mSkeletonModelId(CObjectId::Invalid())
, x440_(CObjectId::Invalid())
, x588_(CObjectId::Invalid())
, mShockwaveWeaponDescId(CObjectId::Invalid())
, x5a8_(CObjectId::Invalid())
, x5b8_(CObjectId::Invalid())
, mTauntInterval(5.0f)
, mTauntVariance(2.0f)
, x5d0_(3.0f)
, x5d4_(2.0f)
, mAttackChance(0.3f)
, mShotAtTime(3.0f)
, mShotAtTimeVariance(1.0f)
, mProjectileAttractionRadius(5e+01f)
, mLauncherHp(1.2e+02f)
, mGrenadeMass(25.0f)
, mGrenadeSpeed(0.4f)
, mGrenadeVelocityMin(2e+01f)
, mGrenadeVelocityMax(5e+01f)
, mGrenadeAngleMin(2e+01f)
, mGrenadeAngleMax(6e+01f)
, mGrenadeNumBounces(2)
, mCanCallForBackup(false)
, mFastWhenAttractingEnergy(true) {}

SLdrOmegaPirateMP1::~SLdrOmegaPirateMP1() {}

void SLdrOmegaPirateMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrOmegaPirateMP1::Load(SLdrOmegaPirateMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf5b10a05:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0x217d6cb4:
      SLdrActorInformation_MP1Typedef::Load(to.x218_, in, context);
      break;
    case 0xf21d0d95:
      to.mEnergyAbsorbParticleDescId = CObjectId(in);
      break;
    case 0xf0755e85:
      to.mEnergyAbsorbSfxId = CObjectId(in);
      break;
    case 0x9f951e6d:
      SLdrAnimSet_MP1Typedef::Load(to.mLauncherAnimParams, in, context);
      break;
    case 0x63903958:
      to.mLauncherParticleGenDescId = CObjectId(in);
      break;
    case 0xc4465a46:
      to.mLauncherSfxId = CObjectId(in);
      break;
    case 0xd7982a26:
      to.mGrenadeModelId = CObjectId(in);
      break;
    case 0x7ef6eec5:
      to.mGrenadeElementGenDescId1 = CObjectId(in);
      break;
    case 0x38b35161:
      to.mGrenadeElementGenDescId2 = CObjectId(in);
      break;
    case 0x50025ca7:
      to.mGrenadeElementGenDescId3 = CObjectId(in);
      break;
    case 0x82951626:
      to.mGrenadeElementGenDescId4 = CObjectId(in);
      break;
    case 0x9797597b:
      to.mGrenadeBounceSfxId = CObjectId(in);
      break;
    case 0x9f20cdd9:
      to.mGrenadeExplodeSfxId = CObjectId(in);
      break;
    case 0x79d14d24:
      to.mShockwaveParticleDescId = CObjectId(in);
      break;
    case 0x5fd0686e:
      to.mShockwaveElectrocuteSfxId = CObjectId(in);
      break;
    case 0xf1a523dd:
      to.x410_ = CObjectId(in);
      break;
    case 0x98baaf92:
      to.x420_ = CObjectId(in);
      break;
    case 0x0f4eb7af:
      to.mSkeletonModelId = CObjectId(in);
      break;
    case 0xc3b33492:
      to.x440_ = CObjectId(in);
      break;
    case 0x1880eab0:
      SLdrActorInformation_MP1Typedef::Load(to.mLauncherActParams, in, context);
      break;
    case 0xe2cbb650:
      SLdrContactDamage_MP1Typedef::Load(to.mGrenadeDamageInfo, in, context);
      break;
    case 0x127a1551:
      SLdrContactDamage_MP1Typedef::Load(to.mShockwaveDamageInfo, in, context);
      break;
    case 0xd8926ced:
      to.x588_ = CObjectId(in);
      break;
    case 0xf687e7d9:
      to.mShockwaveWeaponDescId = CObjectId(in);
      break;
    case 0xfe37ba58:
      to.x5a8_ = CObjectId(in);
      break;
    case 0x80d69085:
      to.x5b8_ = CObjectId(in);
      break;
    case 0x2cbddde5:
      to.mTauntInterval = in.ReadReal32();
      break;
    case 0x75b018c7:
      to.mTauntVariance = in.ReadReal32();
      break;
    case 0x53de5567:
      to.x5d0_ = in.ReadReal32();
      break;
    case 0x3f69fb39:
      to.x5d4_ = in.ReadReal32();
      break;
    case 0xc811a62e:
      to.mAttackChance = in.ReadReal32();
      break;
    case 0xeb52dadb:
      to.mShotAtTime = in.ReadReal32();
      break;
    case 0xb47fe6bb:
      to.mShotAtTimeVariance = in.ReadReal32();
      break;
    case 0x05fdf5ca:
      to.mProjectileAttractionRadius = in.ReadReal32();
      break;
    case 0x394a748b:
      to.mLauncherHp = in.ReadReal32();
      break;
    case 0x6046788a:
      to.mGrenadeMass = in.ReadReal32();
      break;
    case 0xe43b9cb9:
      to.mGrenadeSpeed = in.ReadReal32();
      break;
    case 0xdbb75a8c:
      to.mGrenadeVelocityMin = in.ReadReal32();
      break;
    case 0x6a0af7fb:
      to.mGrenadeVelocityMax = in.ReadReal32();
      break;
    case 0xae9e5860:
      to.mGrenadeAngleMin = in.ReadReal32();
      break;
    case 0x757bdc59:
      to.mGrenadeAngleMax = in.ReadReal32();
      break;
    case 0x30fb34fd:
      to.mGrenadeNumBounces = in.ReadInt32();
      break;
    case 0xd99372ba:
      to.mCanCallForBackup = in.ReadBool();
      break;
    case 0x6c39bcb5:
      to.mFastWhenAttractingEnergy = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrOmegaPirateMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf5b10a05:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x217d6cb4:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x9f951e6d:
      size += SLdrAnimSet_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x1880eab0:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xe2cbb650:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x127a1551:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrOmegaPirateMP1::DeepCopyTo(const SLdrOmegaPirateMP1& from, SLdrOmegaPirateMP1& to) {
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.x218_, to.x218_);
  to.mEnergyAbsorbParticleDescId = from.mEnergyAbsorbParticleDescId;
  to.mEnergyAbsorbSfxId = from.mEnergyAbsorbSfxId;
  SLdrAnimSet_MP1Typedef::DeepCopyTo(from.mLauncherAnimParams, to.mLauncherAnimParams);
  to.mLauncherParticleGenDescId = from.mLauncherParticleGenDescId;
  to.mLauncherSfxId = from.mLauncherSfxId;
  to.mGrenadeModelId = from.mGrenadeModelId;
  to.mGrenadeElementGenDescId1 = from.mGrenadeElementGenDescId1;
  to.mGrenadeElementGenDescId2 = from.mGrenadeElementGenDescId2;
  to.mGrenadeElementGenDescId3 = from.mGrenadeElementGenDescId3;
  to.mGrenadeElementGenDescId4 = from.mGrenadeElementGenDescId4;
  to.mGrenadeBounceSfxId = from.mGrenadeBounceSfxId;
  to.mGrenadeExplodeSfxId = from.mGrenadeExplodeSfxId;
  to.mShockwaveParticleDescId = from.mShockwaveParticleDescId;
  to.mShockwaveElectrocuteSfxId = from.mShockwaveElectrocuteSfxId;
  to.x410_ = from.x410_;
  to.x420_ = from.x420_;
  to.mSkeletonModelId = from.mSkeletonModelId;
  to.x440_ = from.x440_;
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mLauncherActParams, to.mLauncherActParams);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mGrenadeDamageInfo, to.mGrenadeDamageInfo);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mShockwaveDamageInfo, to.mShockwaveDamageInfo);
  to.x588_ = from.x588_;
  to.mShockwaveWeaponDescId = from.mShockwaveWeaponDescId;
  to.x5a8_ = from.x5a8_;
  to.x5b8_ = from.x5b8_;
  to.mTauntInterval = from.mTauntInterval;
  to.mTauntVariance = from.mTauntVariance;
  to.x5d0_ = from.x5d0_;
  to.x5d4_ = from.x5d4_;
  to.mAttackChance = from.mAttackChance;
  to.mShotAtTime = from.mShotAtTime;
  to.mShotAtTimeVariance = from.mShotAtTimeVariance;
  to.mProjectileAttractionRadius = from.mProjectileAttractionRadius;
  to.mLauncherHp = from.mLauncherHp;
  to.mGrenadeMass = from.mGrenadeMass;
  to.mGrenadeSpeed = from.mGrenadeSpeed;
  to.mGrenadeVelocityMin = from.mGrenadeVelocityMin;
  to.mGrenadeVelocityMax = from.mGrenadeVelocityMax;
  to.mGrenadeAngleMin = from.mGrenadeAngleMin;
  to.mGrenadeAngleMax = from.mGrenadeAngleMax;
  to.mGrenadeNumBounces = from.mGrenadeNumBounces;
  to.mCanCallForBackup = from.mCanCallForBackup;
  to.mFastWhenAttractingEnergy = from.mFastWhenAttractingEnergy;
}

SLdrOmegaPirateMP1 SLdrOmegaPirateMP1::MakeCopy(const SLdrOmegaPirateMP1& from) {
  SLdrOmegaPirateMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrOmegaPirateMP1);
