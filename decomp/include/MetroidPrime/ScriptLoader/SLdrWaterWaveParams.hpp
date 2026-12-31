#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrWaterWaveParams final {
  float x0_;
  float x4_;
  float x8_;
  float xc_;
  float x10_;

  SLdrWaterWaveParams();
  SLdrWaterWaveParams(SLdrWaterWaveParams&& other) = default;
  ~SLdrWaterWaveParams();
  SLdrWaterWaveParams& operator=(SLdrWaterWaveParams&& other) = default;

  static void Load(SLdrWaterWaveParams& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrWaterWaveParams& from, SLdrWaterWaveParams& to);
  static SLdrWaterWaveParams MakeCopy(const SLdrWaterWaveParams& from);
};
CHECK_SIZEOF(SLdrWaterWaveParams, 0x14);
