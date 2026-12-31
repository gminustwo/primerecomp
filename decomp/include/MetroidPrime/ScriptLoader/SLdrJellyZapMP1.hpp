#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"

struct SLdrJellyZapMP1 final : SGOComponentProperties {
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  SLdrContactDamage_MP1Typedef mAttackDamage;
  float mAttackRadius;
  float x32c_;
  float x330_;
  float x334_;
  float mAttackDelay;
  float x33c_;
  float x340_;
  float x344_;
  float mPriority;
  float mRepulseRadius;
  float mAttractRadius;
  float x354_;
  bool x358_;

  SLdrJellyZapMP1();
  SLdrJellyZapMP1(SLdrJellyZapMP1&& other) = default;
  ~SLdrJellyZapMP1() override;
  SLdrJellyZapMP1& operator=(SLdrJellyZapMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrJellyZapMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrJellyZapMP1& from, SLdrJellyZapMP1& to);
  static SLdrJellyZapMP1 MakeCopy(const SLdrJellyZapMP1& from);
};
CHECK_SIZEOF(SLdrJellyZapMP1, 0x360);
