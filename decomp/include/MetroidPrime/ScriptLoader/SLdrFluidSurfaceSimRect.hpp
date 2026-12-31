#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFluidSurfaceSimRect final {
  uint x0_;
  uint x4_;
  uint x8_;
  uint xc_;

  SLdrFluidSurfaceSimRect();
  SLdrFluidSurfaceSimRect(SLdrFluidSurfaceSimRect&& other) = default;
  ~SLdrFluidSurfaceSimRect();
  SLdrFluidSurfaceSimRect& operator=(SLdrFluidSurfaceSimRect&& other) = default;

  static void Load(SLdrFluidSurfaceSimRect& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFluidSurfaceSimRect& from, SLdrFluidSurfaceSimRect& to);
  static SLdrFluidSurfaceSimRect MakeCopy(const SLdrFluidSurfaceSimRect& from);
};
CHECK_SIZEOF(SLdrFluidSurfaceSimRect, 0x10);
