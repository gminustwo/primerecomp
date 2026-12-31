#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"

struct SLdrPhazonHealingNoduleMP1 final : SGOComponentProperties {
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  CObjectId mParticleDescId;
  rstl::string mActorLctr;
  bool x328_;

  SLdrPhazonHealingNoduleMP1();
  SLdrPhazonHealingNoduleMP1(SLdrPhazonHealingNoduleMP1&& other) = default;
  ~SLdrPhazonHealingNoduleMP1() override;
  SLdrPhazonHealingNoduleMP1& operator=(SLdrPhazonHealingNoduleMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPhazonHealingNoduleMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPhazonHealingNoduleMP1& from, SLdrPhazonHealingNoduleMP1& to);
  static SLdrPhazonHealingNoduleMP1 MakeCopy(const SLdrPhazonHealingNoduleMP1& from);
};
CHECK_SIZEOF(SLdrPhazonHealingNoduleMP1, 0x330);
