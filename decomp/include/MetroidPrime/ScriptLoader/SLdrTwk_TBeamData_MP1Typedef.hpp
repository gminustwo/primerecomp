#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTwk_ProjectileEnergyLevel_MP1Typedef.hpp"

struct SLdrTwk_TBeamData_MP1Typedef final {
  SLdrTwk_ProjectileEnergyLevel_MP1Typedef mTwk_ProjectileEnergyLevel;

  SLdrTwk_TBeamData_MP1Typedef();
  SLdrTwk_TBeamData_MP1Typedef(SLdrTwk_TBeamData_MP1Typedef&& other) = default;
  ~SLdrTwk_TBeamData_MP1Typedef();
  SLdrTwk_TBeamData_MP1Typedef& operator=(SLdrTwk_TBeamData_MP1Typedef&& other) = default;

  static void Load(SLdrTwk_TBeamData_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTwk_TBeamData_MP1Typedef& from, SLdrTwk_TBeamData_MP1Typedef& to);
  static SLdrTwk_TBeamData_MP1Typedef MakeCopy(const SLdrTwk_TBeamData_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrTwk_TBeamData_MP1Typedef, 0x30);
