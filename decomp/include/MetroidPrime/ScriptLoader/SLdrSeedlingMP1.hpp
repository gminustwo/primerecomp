#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"

struct SLdrSeedlingMP1 final : SGOComponentProperties {
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  CObjectId mNeedleModel;
  CObjectId mWeaponId;
  SLdrContactDamage_MP1Typedef mProjectileDamage;
  SLdrContactDamage_MP1Typedef mDeathDamage;
  float x370_;
  float x374_;
  float x378_;
  float x37c_;

  SLdrSeedlingMP1();
  SLdrSeedlingMP1(SLdrSeedlingMP1&& other) = default;
  ~SLdrSeedlingMP1() override;
  SLdrSeedlingMP1& operator=(SLdrSeedlingMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSeedlingMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSeedlingMP1& from, SLdrSeedlingMP1& to);
  static SLdrSeedlingMP1 MakeCopy(const SLdrSeedlingMP1& from);
};
CHECK_SIZEOF(SLdrSeedlingMP1, 0x380);
