#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"

struct SLdrFlyingPirateMP1 final : SGOComponentProperties {
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  CObjectId mGunProjectile;
  CObjectId mGunSfx;
  CObjectId mAltProjectile1;
  CObjectId mAltProjectile2;
  CObjectId mParticleGenDesc;
  CObjectId mRagDollSfx1;
  CObjectId mRagDollSfx2;
  CObjectId mParticleGen1;
  CObjectId mParticleGen2;
  CObjectId mParticleGen3;
  CObjectId mKnockBackSfx;
  CObjectId mDeathSfx;
  SLdrContactDamage_MP1Typedef mGunProjectileDamage;
  SLdrContactDamage_MP1Typedef mAltProjectileDamage;
  SLdrContactDamage_MP1Typedef x410_;
  CObjectId x438_;
  CObjectId x448_;
  CObjectId x458_;
  CObjectId x468_;
  CObjectId x478_;
  CObjectId x488_;
  CObjectId x498_;
  CObjectId x4a8_;
  CObjectId x4b8_;
  CObjectId x4c8_;
  CObjectId x4d8_;
  float mMaxCoverDistance;
  float mHearingDistance;
  int mType;
  float mKnockBackDelay;
  float mFlyingHeight;
  float x4fc_;
  float x500_;
  float x504_;
  float x508_;
  float mCoverCheckChance;
  float x510_;
  float x514_;
  float mAggressionChance;
  float x51c_;
  float mProjectileHomingDistance;
  float x524_;

  SLdrFlyingPirateMP1();
  SLdrFlyingPirateMP1(SLdrFlyingPirateMP1&& other) = default;
  ~SLdrFlyingPirateMP1() override;
  SLdrFlyingPirateMP1& operator=(SLdrFlyingPirateMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrFlyingPirateMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFlyingPirateMP1& from, SLdrFlyingPirateMP1& to);
  static SLdrFlyingPirateMP1 MakeCopy(const SLdrFlyingPirateMP1& from);
};
CHECK_SIZEOF(SLdrFlyingPirateMP1, 0x528);
