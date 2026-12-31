#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrWaterRainDropRippleData final {
  CObjectId x0_;
  float x10_;
  float x14_;
  float x18_;
  float x1c_;
  float x20_;
  float x24_;
  float x28_;
  float x2c_;
  float x30_;
  float x34_;

  SLdrWaterRainDropRippleData();
  SLdrWaterRainDropRippleData(SLdrWaterRainDropRippleData&& other) = default;
  ~SLdrWaterRainDropRippleData();
  SLdrWaterRainDropRippleData& operator=(SLdrWaterRainDropRippleData&& other) = default;

  static void Load(SLdrWaterRainDropRippleData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrWaterRainDropRippleData& from, SLdrWaterRainDropRippleData& to);
  static SLdrWaterRainDropRippleData MakeCopy(const SLdrWaterRainDropRippleData& from);
};
CHECK_SIZEOF(SLdrWaterRainDropRippleData, 0x38);
