#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimSet_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVulnerability_MP1Typedef.hpp"

struct SLdrMetroidMP1 final : SGOComponentProperties {
  SLdrAnimSet_MP1Typedef mRedAnimation;
  SLdrAnimSet_MP1Typedef mWhiteAnimation;
  SLdrAnimSet_MP1Typedef mPurpleAnimation;
  SLdrAnimSet_MP1Typedef mYellowAnimation;
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  SLdrVulnerability_MP1Typedef mFrozenVulnerability;
  SLdrVulnerability_MP1Typedef mEnergyDrainVulnerability;
  int x4e8_;
  float mEnergyDrainPerSecond;
  float mMaxEnergyDrainAllowed;
  float mTelegraphAttackTime;
  float mStage2GrowthScale;
  float mStage2GrowthEnergy;
  float mExplosionGrowthEnergy;
  bool x504_;
  bool x505_;
  bool x506_;
  bool x507_;
  bool x508_;

  SLdrMetroidMP1();
  SLdrMetroidMP1(SLdrMetroidMP1&& other) = default;
  ~SLdrMetroidMP1() override;
  SLdrMetroidMP1& operator=(SLdrMetroidMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrMetroidMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMetroidMP1& from, SLdrMetroidMP1& to);
  static SLdrMetroidMP1 MakeCopy(const SLdrMetroidMP1& from);
};
CHECK_SIZEOF(SLdrMetroidMP1, 0x510);
