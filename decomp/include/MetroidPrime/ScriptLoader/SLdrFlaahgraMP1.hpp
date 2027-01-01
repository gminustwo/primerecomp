#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimSet_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVulnerability_MP1Typedef.hpp"

struct SLdrFlaahgraMP1 final : SGOComponentProperties {
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef x218_;
  CObjectId mProjectileRes;
  CObjectId mChargedProjectileRes;
  CObjectId mGrowingPlantsRes;
  SLdrAnimSet_MP1Typedef mAnimationParameters;
  CObjectId x370_;
  SLdrVulnerability_MP1Typedef mSnakeVulnerability;
  SLdrContactDamage_MP1Typedef mProjectileDamage;
  SLdrContactDamage_MP1Typedef mChargedProjectileDamage;
  SLdrContactDamage_MP1Typedef mBombSlotDamage;
  SLdrActorInformation_MP1Typedef mActorParameters;
  float x554_;
  float x558_;
  float x55c_;
  float mFaintToSmallHP;
  float x564_;
  float x568_;
  float x56c_;

  SLdrFlaahgraMP1();
  SLdrFlaahgraMP1(SLdrFlaahgraMP1&& other) = default;
  ~SLdrFlaahgraMP1() override;
  SLdrFlaahgraMP1& operator=(SLdrFlaahgraMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrFlaahgraMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFlaahgraMP1& from, SLdrFlaahgraMP1& to);
  static SLdrFlaahgraMP1 MakeCopy(const SLdrFlaahgraMP1& from);
};
CHECK_SIZEOF(SLdrFlaahgraMP1, 0x570);
