#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPathFindRegionFlags final {
  bool x0_;
  bool x1_;
  bool x2_;
  bool x3_;
  bool x4_;
  bool x5_;
  bool x6_;
  bool x7_;
  bool x8_;

  SLdrPathFindRegionFlags();
  SLdrPathFindRegionFlags(SLdrPathFindRegionFlags&& other) = default;
  ~SLdrPathFindRegionFlags();
  SLdrPathFindRegionFlags& operator=(SLdrPathFindRegionFlags&& other) = default;

  static void Load(SLdrPathFindRegionFlags& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPathFindRegionFlags& from, SLdrPathFindRegionFlags& to);
  static SLdrPathFindRegionFlags MakeCopy(const SLdrPathFindRegionFlags& from);
};
CHECK_SIZEOF(SLdrPathFindRegionFlags, 0x9);
