#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTwk_ACSAnim_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTwk_BombExplosion_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTwk_Grapple_Beam_Resource_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTwk_MuzzleEffect_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTwk_TBeamData_MP1Typedef.hpp"

struct SLdrTwk_GunRes_MP1Typedef final {
  SLdrTwk_ACSAnim_MP1Typedef mTwk_ACSAnim;
  rstl::string mHoloTransition;
  SLdrTwk_BombExplosion_MP1Typedef mTwk_BombExplosion;
  rstl::string mPowerBombExplode;
  rstl::string mPowerBombSecondary;
  SLdrTwk_TBeamData_MP1Typedef mPowerBeam;
  SLdrTwk_TBeamData_MP1Typedef mIceBeam;
  SLdrTwk_TBeamData_MP1Typedef mWaveBeam;
  SLdrTwk_TBeamData_MP1Typedef mPlasmaBeam;
  SLdrTwk_TBeamData_MP1Typedef mPhazonBeam;
  SLdrTwk_MuzzleEffect_MP1Typedef mMuzzle;
  SLdrTwk_MuzzleEffect_MP1Typedef mCharge;
  SLdrTwk_MuzzleEffect_MP1Typedef mAuxMuzzle;
  SLdrTwk_Grapple_Beam_Resource_MP1Typedef mTwk_Grapple_Beam_Resource;

  SLdrTwk_GunRes_MP1Typedef();
  SLdrTwk_GunRes_MP1Typedef(SLdrTwk_GunRes_MP1Typedef&& other) = default;
  ~SLdrTwk_GunRes_MP1Typedef();
  SLdrTwk_GunRes_MP1Typedef& operator=(SLdrTwk_GunRes_MP1Typedef&& other) = default;

  static void Load(SLdrTwk_GunRes_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTwk_GunRes_MP1Typedef& from, SLdrTwk_GunRes_MP1Typedef& to);
  static SLdrTwk_GunRes_MP1Typedef MakeCopy(const SLdrTwk_GunRes_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrTwk_GunRes_MP1Typedef, 0x420);
