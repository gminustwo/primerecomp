#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTwk_ProjectileEnergyLevel_MP1Typedef final {
  rstl::string mNormal;
  rstl::string mCharged;

  SLdrTwk_ProjectileEnergyLevel_MP1Typedef();
  SLdrTwk_ProjectileEnergyLevel_MP1Typedef(SLdrTwk_ProjectileEnergyLevel_MP1Typedef&& other) = default;
  ~SLdrTwk_ProjectileEnergyLevel_MP1Typedef();
  SLdrTwk_ProjectileEnergyLevel_MP1Typedef& operator=(SLdrTwk_ProjectileEnergyLevel_MP1Typedef&& other) = default;

  static void Load(SLdrTwk_ProjectileEnergyLevel_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTwk_ProjectileEnergyLevel_MP1Typedef& from, SLdrTwk_ProjectileEnergyLevel_MP1Typedef& to);
  static SLdrTwk_ProjectileEnergyLevel_MP1Typedef MakeCopy(const SLdrTwk_ProjectileEnergyLevel_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrTwk_ProjectileEnergyLevel_MP1Typedef, 0x30);
