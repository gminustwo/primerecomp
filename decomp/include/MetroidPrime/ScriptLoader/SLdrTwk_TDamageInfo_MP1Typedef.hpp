#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTwk_TDamageInfo_MP1Typedef final {
  int mWeaponType;
  float mDamage;
  float mRadiusDamage;
  float mRadius;
  float mKnockback;

  SLdrTwk_TDamageInfo_MP1Typedef();
  SLdrTwk_TDamageInfo_MP1Typedef(SLdrTwk_TDamageInfo_MP1Typedef&& other) = default;
  ~SLdrTwk_TDamageInfo_MP1Typedef();
  SLdrTwk_TDamageInfo_MP1Typedef& operator=(SLdrTwk_TDamageInfo_MP1Typedef&& other) = default;

  static void Load(SLdrTwk_TDamageInfo_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTwk_TDamageInfo_MP1Typedef& from, SLdrTwk_TDamageInfo_MP1Typedef& to);
  static SLdrTwk_TDamageInfo_MP1Typedef MakeCopy(const SLdrTwk_TDamageInfo_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrTwk_TDamageInfo_MP1Typedef, 0x14);
