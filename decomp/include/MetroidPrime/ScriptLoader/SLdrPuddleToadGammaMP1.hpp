#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVector_MP1Typedef.hpp"

struct SLdrPuddleToadGammaMP1 final : SGOComponentProperties {
  SLdrVector_MP1Typedef mLocalShootDir;
  CObjectId mDcln;
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  SLdrContactDamage_MP1Typedef mPlayerShootDamage;
  SLdrContactDamage_MP1Typedef x348_;
  int mFlavor;
  float mSuckForceMultiplier;
  float mSuckAngle;
  float mPlayerSuckRange;
  float mPlayerShootSpeed;
  float mShouldAttackWaitTime;
  float mSpotPlayerWaitTime;

  SLdrPuddleToadGammaMP1();
  SLdrPuddleToadGammaMP1(SLdrPuddleToadGammaMP1&& other) = default;
  ~SLdrPuddleToadGammaMP1() override;
  SLdrPuddleToadGammaMP1& operator=(SLdrPuddleToadGammaMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPuddleToadGammaMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPuddleToadGammaMP1& from, SLdrPuddleToadGammaMP1& to);
  static SLdrPuddleToadGammaMP1 MakeCopy(const SLdrPuddleToadGammaMP1& from);
};
CHECK_SIZEOF(SLdrPuddleToadGammaMP1, 0x390);
