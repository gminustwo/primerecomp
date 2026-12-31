#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTwk_TGunResources_MP1Typedef final {
  rstl::string mPowerBeam;
  rstl::string mIceBeam;
  rstl::string mWaveBeam;
  rstl::string mPlasmaBeam;
  rstl::string mPhazonBeam;

  SLdrTwk_TGunResources_MP1Typedef();
  SLdrTwk_TGunResources_MP1Typedef(SLdrTwk_TGunResources_MP1Typedef&& other) = default;
  ~SLdrTwk_TGunResources_MP1Typedef();
  SLdrTwk_TGunResources_MP1Typedef& operator=(SLdrTwk_TGunResources_MP1Typedef&& other) = default;

  static void Load(SLdrTwk_TGunResources_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTwk_TGunResources_MP1Typedef& from, SLdrTwk_TGunResources_MP1Typedef& to);
  static SLdrTwk_TGunResources_MP1Typedef MakeCopy(const SLdrTwk_TGunResources_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrTwk_TGunResources_MP1Typedef, 0x78);
