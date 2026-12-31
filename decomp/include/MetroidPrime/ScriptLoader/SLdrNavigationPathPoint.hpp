#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPathFindRegionFlags.hpp"

struct SLdrNavigationPathPoint final : SGOComponentProperties {
  SLdrPathFindRegionFlags mPathFindRegionFlags;
  float x14_;

  SLdrNavigationPathPoint();
  SLdrNavigationPathPoint(SLdrNavigationPathPoint&& other) = default;
  ~SLdrNavigationPathPoint() override;
  SLdrNavigationPathPoint& operator=(SLdrNavigationPathPoint&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrNavigationPathPoint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrNavigationPathPoint& from, SLdrNavigationPathPoint& to);
  static SLdrNavigationPathPoint MakeCopy(const SLdrNavigationPathPoint& from);
};
CHECK_SIZEOF(SLdrNavigationPathPoint, 0x18);
