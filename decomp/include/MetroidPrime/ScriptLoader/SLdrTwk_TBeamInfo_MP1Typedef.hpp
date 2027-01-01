#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTwk_TWeaponDamage_MP1Typedef.hpp"

struct SLdrTwk_TBeamInfo_MP1Typedef final {
  SLdrTwk_TWeaponDamage_MP1Typedef mTwk_TWeaponDamage;
  float mCoolDown;

  SLdrTwk_TBeamInfo_MP1Typedef();
  SLdrTwk_TBeamInfo_MP1Typedef(SLdrTwk_TBeamInfo_MP1Typedef&& other) = default;
  ~SLdrTwk_TBeamInfo_MP1Typedef();
  SLdrTwk_TBeamInfo_MP1Typedef& operator=(SLdrTwk_TBeamInfo_MP1Typedef&& other) = default;

  static void Load(SLdrTwk_TBeamInfo_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTwk_TBeamInfo_MP1Typedef& from, SLdrTwk_TBeamInfo_MP1Typedef& to);
  static SLdrTwk_TBeamInfo_MP1Typedef MakeCopy(const SLdrTwk_TBeamInfo_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrTwk_TBeamInfo_MP1Typedef, 0x2c);
