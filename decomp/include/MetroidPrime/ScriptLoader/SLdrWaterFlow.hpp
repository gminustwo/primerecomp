#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFluidSurfaceSimRect.hpp"

struct SLdrWaterFlow final {
  CObjectId x0_;
  TSLdrVector< SLdrFluidSurfaceSimRect > x10_;
  float x38_;
  float x3c_;
  float x40_;
  float x44_;
  float x48_;
  float x4c_;
  float x50_;
  float x54_;
  float x58_;
  float x5c_;

  SLdrWaterFlow();
  SLdrWaterFlow(SLdrWaterFlow&& other) = default;
  ~SLdrWaterFlow();
  SLdrWaterFlow& operator=(SLdrWaterFlow&& other) = default;

  static void Load(SLdrWaterFlow& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrWaterFlow& from, SLdrWaterFlow& to);
  static SLdrWaterFlow MakeCopy(const SLdrWaterFlow& from);
};
CHECK_SIZEOF(SLdrWaterFlow, 0x60);
