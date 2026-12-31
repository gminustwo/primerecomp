#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimSet_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"

struct SLdrElitePirateMP1 final : SGOComponentProperties {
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
  SLdrActorInformation_MP1Typedef mLauncherActParams;
  SLdrContactDamage_MP1Typedef mGrenadeDamageInfo;
  SLdrContactDamage_MP1Typedef mShockwaveDamageInfo;
  CObjectId mShockwaveWeaponDescId;
  float mTauntInterval;
  float mTauntVariance;
  float x570_;
  float x574_;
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

  SLdrElitePirateMP1();
  SLdrElitePirateMP1(SLdrElitePirateMP1&& other) = default;
  ~SLdrElitePirateMP1() override;
  SLdrElitePirateMP1& operator=(SLdrElitePirateMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrElitePirateMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrElitePirateMP1& from, SLdrElitePirateMP1& to);
  static SLdrElitePirateMP1 MakeCopy(const SLdrElitePirateMP1& from);
};
CHECK_SIZEOF(SLdrElitePirateMP1, 0x5b0);
