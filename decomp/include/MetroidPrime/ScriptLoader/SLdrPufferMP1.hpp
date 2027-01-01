#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"

struct SLdrPufferMP1 final : SGOComponentProperties {
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  CObjectId mCloudEffect;
  CObjectId mCloudSteam;
  CObjectId mSfxId;
  SLdrContactDamage_MP1Typedef mCloudDamage;
  SLdrContactDamage_MP1Typedef mExplosionDamage;
  CMayaSpline mSpline;
  float mHoverSpeed;
  float x3bc_;
  bool x3c0_;
  bool x3c1_;
  bool x3c2_;

  SLdrPufferMP1();
  SLdrPufferMP1(SLdrPufferMP1&& other) = default;
  ~SLdrPufferMP1() override;
  SLdrPufferMP1& operator=(SLdrPufferMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPufferMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPufferMP1& from, SLdrPufferMP1& to);
  static SLdrPufferMP1 MakeCopy(const SLdrPufferMP1& from);
};
CHECK_SIZEOF(SLdrPufferMP1, 0x3c8);
