#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"

struct SLdrMetroidPrimeStage2MP1 final : SGOComponentProperties {
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  CObjectId mParticle1;
  CObjectId mElectric;
  CObjectId mSfxId;
  CObjectId mParticle2;
  SLdrContactDamage_MP1Typedef mContactDamage;
  CObjectId x368_;
  CObjectId x378_;

  SLdrMetroidPrimeStage2MP1();
  SLdrMetroidPrimeStage2MP1(SLdrMetroidPrimeStage2MP1&& other) = default;
  ~SLdrMetroidPrimeStage2MP1() override;
  SLdrMetroidPrimeStage2MP1& operator=(SLdrMetroidPrimeStage2MP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrMetroidPrimeStage2MP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMetroidPrimeStage2MP1& from, SLdrMetroidPrimeStage2MP1& to);
  static SLdrMetroidPrimeStage2MP1 MakeCopy(const SLdrMetroidPrimeStage2MP1& from);
};
CHECK_SIZEOF(SLdrMetroidPrimeStage2MP1, 0x388);
