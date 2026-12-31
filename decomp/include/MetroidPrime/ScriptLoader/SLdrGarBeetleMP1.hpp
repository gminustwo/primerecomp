#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVector_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVulnerability_MP1Typedef.hpp"

struct SLdrGarBeetleMP1 final : SGOComponentProperties {
  SLdrVector_MP1Typedef mTailAimReference;
  CObjectId mTailModel;
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  SLdrContactDamage_MP1Typedef mTouchDamage;
  SLdrVulnerability_MP1Typedef mTailVuln;
  SLdrVulnerability_MP1Typedef mPlatingVuln;
  int mFlavor;
  float x434_;
  int mEntranceType;
  float mInitialAttackDelay;
  float mRetreatTime;
  bool x444_;

  SLdrGarBeetleMP1();
  SLdrGarBeetleMP1(SLdrGarBeetleMP1&& other) = default;
  ~SLdrGarBeetleMP1() override;
  SLdrGarBeetleMP1& operator=(SLdrGarBeetleMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrGarBeetleMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGarBeetleMP1& from, SLdrGarBeetleMP1& to);
  static SLdrGarBeetleMP1 MakeCopy(const SLdrGarBeetleMP1& from);
};
CHECK_SIZEOF(SLdrGarBeetleMP1, 0x448);
