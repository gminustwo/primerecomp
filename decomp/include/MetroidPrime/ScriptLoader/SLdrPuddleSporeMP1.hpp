#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"

struct SLdrPuddleSporeMP1 final : SGOComponentProperties {
  CObjectId mGlowFx;
  CObjectId mWeapon;
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  SLdrContactDamage_MP1Typedef mProjectileDamage;
  int mFlavor;
  float mGlowDuration;
  float mAttackDelay;
  float mTurnDelay;
  float x358_;
  float mKnockPlayerImpulse;
  float x360_;
  bool x364_;

  SLdrPuddleSporeMP1();
  SLdrPuddleSporeMP1(SLdrPuddleSporeMP1&& other) = default;
  ~SLdrPuddleSporeMP1() override;
  SLdrPuddleSporeMP1& operator=(SLdrPuddleSporeMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPuddleSporeMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPuddleSporeMP1& from, SLdrPuddleSporeMP1& to);
  static SLdrPuddleSporeMP1 MakeCopy(const SLdrPuddleSporeMP1& from);
};
CHECK_SIZEOF(SLdrPuddleSporeMP1, 0x368);
