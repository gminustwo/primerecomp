#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTwk_TGunResources_MP1Typedef.hpp"

struct SLdrTwk_TBallTransitionResources_MP1Typedef final {
  rstl::string mBallTransitionsANCS;
  SLdrTwk_TGunResources_MP1Typedef mTwk_TGunResources;

  SLdrTwk_TBallTransitionResources_MP1Typedef();
  SLdrTwk_TBallTransitionResources_MP1Typedef(SLdrTwk_TBallTransitionResources_MP1Typedef&& other) = default;
  ~SLdrTwk_TBallTransitionResources_MP1Typedef();
  SLdrTwk_TBallTransitionResources_MP1Typedef& operator=(SLdrTwk_TBallTransitionResources_MP1Typedef&& other) = default;

  static void Load(SLdrTwk_TBallTransitionResources_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTwk_TBallTransitionResources_MP1Typedef& from, SLdrTwk_TBallTransitionResources_MP1Typedef& to);
  static SLdrTwk_TBallTransitionResources_MP1Typedef MakeCopy(const SLdrTwk_TBallTransitionResources_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrTwk_TBallTransitionResources_MP1Typedef, 0x90);
