#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimSet_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"

struct SLdrOmegaPirateMP1 final : SGOComponentProperties {
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef x218_;
  CObjectId mEnergyAbsorbParticleDescId;
  CObjectId mEnergyAbsorbSfxId;
  SLdrAnimSet_MP1Typedef mLauncherAnimParams;
  CObjectId mLauncherParticleGenDescId;
  CObjectId mLauncherSfxId;
  CObjectId mGrenadeModelId;
  CObjectId mGrenadeElementGenDescId1;
  CObjectId mGrenadeElementGenDescId2;
  CObjectId mGrenadeElementGenDescId3;
  CObjectId mGrenadeElementGenDescId4;
  CObjectId mGrenadeBounceSfxId;
  CObjectId mGrenadeExplodeSfxId;
  CObjectId mShockwaveParticleDescId;
  CObjectId mShockwaveElectrocuteSfxId;
  CObjectId x410_;
  CObjectId x420_;
  CObjectId mSkeletonModelId;
  CObjectId x440_;
  SLdrActorInformation_MP1Typedef mLauncherActParams;
  SLdrContactDamage_MP1Typedef mGrenadeDamageInfo;
  SLdrContactDamage_MP1Typedef mShockwaveDamageInfo;
  CObjectId x588_;
  CObjectId mShockwaveWeaponDescId;
  CObjectId x5a8_;
  CObjectId x5b8_;
  float mTauntInterval;
  float mTauntVariance;
  float x5d0_;
  float x5d4_;
  float mAttackChance;
  float mShotAtTime;
  float mShotAtTimeVariance;
  float mProjectileAttractionRadius;
  float mLauncherHp;
  float mGrenadeMass;
  float mGrenadeSpeed;
  float mGrenadeVelocityMin;
  float mGrenadeVelocityMax;
  float mGrenadeAngleMin;
  float mGrenadeAngleMax;
  int mGrenadeNumBounces;
  bool mCanCallForBackup;
  bool mFastWhenAttractingEnergy;

  SLdrOmegaPirateMP1();
  SLdrOmegaPirateMP1(SLdrOmegaPirateMP1&& other) = default;
  ~SLdrOmegaPirateMP1() override;
  SLdrOmegaPirateMP1& operator=(SLdrOmegaPirateMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrOmegaPirateMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrOmegaPirateMP1& from, SLdrOmegaPirateMP1& to);
  static SLdrOmegaPirateMP1 MakeCopy(const SLdrOmegaPirateMP1& from);
};
CHECK_SIZEOF(SLdrOmegaPirateMP1, 0x610);
