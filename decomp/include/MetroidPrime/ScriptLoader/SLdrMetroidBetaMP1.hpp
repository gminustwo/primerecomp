#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVulnerability_MP1Typedef.hpp"

struct SLdrMetroidBetaMP1 final : SGOComponentProperties {
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  SLdrVulnerability_MP1Typedef mFrozenVulnerability;
  SLdrVulnerability_MP1Typedef mEnergyDrainVulnerability;
  CObjectId mElectricParticleId;
  CObjectId mElectricSwooshEffectId;
  CObjectId mElectricMorphBallHitEffectId;
  CObjectId mElectricGunHitEffectId;
  CObjectId mElectricGunFeedbackId;
  float mEnergyDrainPerSec;
  float mMaxEnergyDrainAllowed;
  float mBreakLeashEnergyDrain;
  float mTelegraphAttackTime;
  float mSpecialAttackTime;
  float x44c_;
  float mMaxGrowthScale;
  float mStage2GrowthEnergy;
  float mStage3GrowthEnergy;
  bool mStartsInWall;

  SLdrMetroidBetaMP1();
  SLdrMetroidBetaMP1(SLdrMetroidBetaMP1&& other) = default;
  ~SLdrMetroidBetaMP1() override;
  SLdrMetroidBetaMP1& operator=(SLdrMetroidBetaMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrMetroidBetaMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMetroidBetaMP1& from, SLdrMetroidBetaMP1& to);
  static SLdrMetroidBetaMP1 MakeCopy(const SLdrMetroidBetaMP1& from);
};
CHECK_SIZEOF(SLdrMetroidBetaMP1, 0x460);
