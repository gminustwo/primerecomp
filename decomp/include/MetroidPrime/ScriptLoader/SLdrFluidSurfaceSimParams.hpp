#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFluidSurfaceSimRect.hpp"

struct SLdrFluidSurfaceSimParams final {
  TSLdrVector< SLdrFluidSurfaceSimRect > x0_;
  float x28_;
  float x2c_;
  float x30_;

  SLdrFluidSurfaceSimParams();
  SLdrFluidSurfaceSimParams(SLdrFluidSurfaceSimParams&& other) = default;
  ~SLdrFluidSurfaceSimParams();
  SLdrFluidSurfaceSimParams& operator=(SLdrFluidSurfaceSimParams&& other) = default;

  static void Load(SLdrFluidSurfaceSimParams& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFluidSurfaceSimParams& from, SLdrFluidSurfaceSimParams& to);
  static SLdrFluidSurfaceSimParams MakeCopy(const SLdrFluidSurfaceSimParams& from);
};
CHECK_SIZEOF(SLdrFluidSurfaceSimParams, 0x38);
