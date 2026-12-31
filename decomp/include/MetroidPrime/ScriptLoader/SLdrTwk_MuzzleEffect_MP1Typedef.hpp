#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTwk_MuzzleEffect_MP1Typedef final {
  rstl::string mPowerBeam;
  rstl::string mIceBeam;
  rstl::string mWaveBeam;
  rstl::string mPlasmaBeam;
  rstl::string mPhazonBeam;

  SLdrTwk_MuzzleEffect_MP1Typedef();
  SLdrTwk_MuzzleEffect_MP1Typedef(SLdrTwk_MuzzleEffect_MP1Typedef&& other) = default;
  ~SLdrTwk_MuzzleEffect_MP1Typedef();
  SLdrTwk_MuzzleEffect_MP1Typedef& operator=(SLdrTwk_MuzzleEffect_MP1Typedef&& other) = default;

  static void Load(SLdrTwk_MuzzleEffect_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTwk_MuzzleEffect_MP1Typedef& from, SLdrTwk_MuzzleEffect_MP1Typedef& to);
  static SLdrTwk_MuzzleEffect_MP1Typedef MakeCopy(const SLdrTwk_MuzzleEffect_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrTwk_MuzzleEffect_MP1Typedef, 0x78);
