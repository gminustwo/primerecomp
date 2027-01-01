#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlare1_MP1Typedef.hpp"

struct SLdrVisorFlareMP1 final : SGOComponentProperties {
  SLdrFlare1_MP1Typedef mFlare1;
  SLdrFlare1_MP1Typedef mFlare2;
  SLdrFlare1_MP1Typedef mFlare3;
  SLdrFlare1_MP1Typedef mFlare4;
  SLdrFlare1_MP1Typedef mFlare5;
  int mBlendMode;
  float mFadeTime;
  float mAngularFalloff;
  float mRotationScale;
  int mCombatMode;
  bool mDistanceScaled;

  SLdrVisorFlareMP1();
  SLdrVisorFlareMP1(SLdrVisorFlareMP1&& other) = default;
  ~SLdrVisorFlareMP1() override;
  SLdrVisorFlareMP1& operator=(SLdrVisorFlareMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrVisorFlareMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrVisorFlareMP1& from, SLdrVisorFlareMP1& to);
  static SLdrVisorFlareMP1 MakeCopy(const SLdrVisorFlareMP1& from);
};
CHECK_SIZEOF(SLdrVisorFlareMP1, 0x100);
