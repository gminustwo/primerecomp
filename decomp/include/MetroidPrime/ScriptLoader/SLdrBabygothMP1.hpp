#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVulnerability_MP1Typedef.hpp"

struct SLdrBabygothMP1 final : SGOComponentProperties {
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  CObjectId mFireballWeapon;
  CObjectId x310_;
  CObjectId x320_;
  CObjectId x330_;
  CObjectId x340_;
  CObjectId x350_;
  CObjectId x360_;
  CObjectId mIntermediateCrackParticle;
  CObjectId mCrackOneParticle;
  CObjectId mCrackTwoParticle;
  CObjectId mDestroyShellParticle;
  CObjectId x3b0_;
  CObjectId mCrackOneSfx;
  CObjectId mCrackTwoSfx;
  CObjectId mDestroyShellSfx;
  CObjectId x3f0_;
  CObjectId x400_;
  CObjectId x410_;
  CObjectId x420_;
  SLdrContactDamage_MP1Typedef mFireballDamage;
  SLdrContactDamage_MP1Typedef mAttackContactDamage;
  SLdrContactDamage_MP1Typedef mFireBreathDamage;
  SLdrVulnerability_MP1Typedef mMouthVulnerabilities;
  SLdrVulnerability_MP1Typedef mShellVulnerabilities;
  CObjectId x590_;
  CObjectId mShellHitPoints;
  float mFireballAttackTime;
  float mFireballAttackTimeVariance;
  float mShellCrackSfx;
  float mTimeUntilAttack;
  float mAttackCooldownTime;
  float mInterestTime;

  SLdrBabygothMP1();
  SLdrBabygothMP1(SLdrBabygothMP1&& other) = default;
  ~SLdrBabygothMP1() override;
  SLdrBabygothMP1& operator=(SLdrBabygothMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrBabygothMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrBabygothMP1& from, SLdrBabygothMP1& to);
  static SLdrBabygothMP1 MakeCopy(const SLdrBabygothMP1& from);
};
CHECK_SIZEOF(SLdrBabygothMP1, 0x5c8);
