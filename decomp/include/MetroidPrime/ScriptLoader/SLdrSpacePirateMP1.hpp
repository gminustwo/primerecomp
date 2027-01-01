#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"

struct SLdrSpacePirateMP1 final : SGOComponentProperties {
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  CObjectId mProjectile;
  CObjectId mSoundProjectile;
  CObjectId mKneelAttackShot;
  CObjectId mSoundImpact;
  CObjectId mSoundAlert;
  CObjectId mSoundHurled;
  CObjectId mSoundDeath;
  SLdrContactDamage_MP1Typedef mProjectileDamage;
  SLdrContactDamage_MP1Typedef mBladeDamage;
  SLdrContactDamage_MP1Typedef mKneelAttackDamage;
  float mAggressionCheck;
  float mCoverCheck;
  float mSearchRadius;
  float mFallBackCheck;
  float mFallBackRadius;
  float mHearingRadius;
  int mFlags;
  float mKneelAttackChance;
  float mDodgeCheck;
  float mAverageNextShotTime;
  float mNextShotTimeVariation;
  float mGunTrackDelay;
  int mFirstBurstCount;
  float mCloakOpacity;
  float mMaxCloakOpacity;
  float mDodgeDelayTimeMin;
  float mDodgeDelayTimeMax;
  float x42c_;
  float mAvoidDistance;
  bool x434_;
  bool x435_;

  SLdrSpacePirateMP1();
  SLdrSpacePirateMP1(SLdrSpacePirateMP1&& other) = default;
  ~SLdrSpacePirateMP1() override;
  SLdrSpacePirateMP1& operator=(SLdrSpacePirateMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSpacePirateMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSpacePirateMP1& from, SLdrSpacePirateMP1& to);
  static SLdrSpacePirateMP1 MakeCopy(const SLdrSpacePirateMP1& from);
};
CHECK_SIZEOF(SLdrSpacePirateMP1, 0x438);
