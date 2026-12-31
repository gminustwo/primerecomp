// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrElitePirateMP1.hpp"

SLdrElitePirateMP1::SLdrElitePirateMP1()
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
, mShockwaveWeaponDescId(CObjectId::Invalid())
, mTauntInterval(5.0f)
, mTauntVariance(2.0f)
, x570_(3.0f)
, x574_(2.0f)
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

SLdrElitePirateMP1::~SLdrElitePirateMP1() {}

void SLdrElitePirateMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrElitePirateMP1::Load(SLdrElitePirateMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3735b656:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0xc21a5c54:
      SLdrActorInformation_MP1Typedef::Load(to.x218_, in, context);
      break;
    case 0xe2601536:
      to.mEnergyAbsorbParticleDescId = CObjectId(in);
      break;
    case 0xa9011f66:
      to.mEnergyAbsorbSfxId = CObjectId(in);
      break;
    case 0x6cd6946f:
      SLdrAnimSet_MP1Typedef::Load(to.mLauncherAnimParams, in, context);
      break;
    case 0xf7474dba:
      to.mLauncherParticleGenDescId = CObjectId(in);
      break;
    case 0x4ad5965e:
      to.mLauncherSfxId = CObjectId(in);
      break;
    case 0x7129ff93:
      to.mGrenadeModelId = CObjectId(in);
      break;
    case 0x54eef7aa:
      to.mGrenadeElementGenDescId1 = CObjectId(in);
      break;
    case 0x6903955e:
      to.mGrenadeElementGenDescId2 = CObjectId(in);
      break;
    case 0xe32acfab:
      to.mGrenadeElementGenDescId3 = CObjectId(in);
      break;
    case 0xf8a2db7f:
      to.mGrenadeElementGenDescId4 = CObjectId(in);
      break;
    case 0x9a6019a4:
      to.mGrenadeBounceSfxId = CObjectId(in);
      break;
    case 0x950b32cc:
      to.mGrenadeExplodeSfxId = CObjectId(in);
      break;
    case 0x68e52514:
      to.mShockwaveParticleDescId = CObjectId(in);
      break;
    case 0xe92a7e59:
      to.mShockwaveElectrocuteSfxId = CObjectId(in);
      break;
    case 0x06eeac10:
      to.x410_ = CObjectId(in);
      break;
    case 0x6656454f:
      SLdrActorInformation_MP1Typedef::Load(to.mLauncherActParams, in, context);
      break;
    case 0x01cf621c:
      SLdrContactDamage_MP1Typedef::Load(to.mGrenadeDamageInfo, in, context);
      break;
    case 0x0e7fdc8b:
      SLdrContactDamage_MP1Typedef::Load(to.mShockwaveDamageInfo, in, context);
      break;
    case 0x51a8bcfb:
      to.mShockwaveWeaponDescId = CObjectId(in);
      break;
    case 0x4898c672:
      to.mTauntInterval = in.ReadReal32();
      break;
    case 0x1ff342fa:
      to.mTauntVariance = in.ReadReal32();
      break;
    case 0x5bc1a172:
      to.x570_ = in.ReadReal32();
      break;
    case 0xb0ac069e:
      to.x574_ = in.ReadReal32();
      break;
    case 0x08347111:
      to.mAttackChance = in.ReadReal32();
      break;
    case 0x263a60f9:
      to.mShotAtTime = in.ReadReal32();
      break;
    case 0x1b17c1a4:
      to.mShotAtTimeVariance = in.ReadReal32();
      break;
    case 0x0288322e:
      to.mProjectileAttractionRadius = in.ReadReal32();
      break;
    case 0x2222e5ec:
      to.mLauncherHp = in.ReadReal32();
      break;
    case 0xd8445945:
      to.mGrenadeMass = in.ReadReal32();
      break;
    case 0xa5398624:
      to.mGrenadeSpeed = in.ReadReal32();
      break;
    case 0xd09c0185:
      to.mGrenadeVelocityMin = in.ReadReal32();
      break;
    case 0x320e41e8:
      to.mGrenadeVelocityMax = in.ReadReal32();
      break;
    case 0x65b12760:
      to.mGrenadeAngleMin = in.ReadReal32();
      break;
    case 0xe75125e2:
      to.mGrenadeAngleMax = in.ReadReal32();
      break;
    case 0x1942fc0a:
      to.mGrenadeNumBounces = in.ReadInt32();
      break;
    case 0xf41d9348:
      to.mCanCallForBackup = in.ReadBool();
      break;
    case 0x62121cf5:
      to.mFastWhenAttractingEnergy = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrElitePirateMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3735b656:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xc21a5c54:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x6cd6946f:
      size += SLdrAnimSet_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x6656454f:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x01cf621c:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x0e7fdc8b:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrElitePirateMP1::DeepCopyTo(const SLdrElitePirateMP1& from, SLdrElitePirateMP1& to) {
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
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mLauncherActParams, to.mLauncherActParams);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mGrenadeDamageInfo, to.mGrenadeDamageInfo);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mShockwaveDamageInfo, to.mShockwaveDamageInfo);
  to.mShockwaveWeaponDescId = from.mShockwaveWeaponDescId;
  to.mTauntInterval = from.mTauntInterval;
  to.mTauntVariance = from.mTauntVariance;
  to.x570_ = from.x570_;
  to.x574_ = from.x574_;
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

SLdrElitePirateMP1 SLdrElitePirateMP1::MakeCopy(const SLdrElitePirateMP1& from) {
  SLdrElitePirateMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrElitePirateMP1);
