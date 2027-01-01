#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWaterDirection.hpp"

struct SLdrWaterNormalMap final {
  CObjectId x0_;
  SLdrWaterDirection mWaterDirection;
  float x18_;
  float x1c_;

  SLdrWaterNormalMap();
  SLdrWaterNormalMap(SLdrWaterNormalMap&& other) = default;
  ~SLdrWaterNormalMap();
  SLdrWaterNormalMap& operator=(SLdrWaterNormalMap&& other) = default;

  static void Load(SLdrWaterNormalMap& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrWaterNormalMap& from, SLdrWaterNormalMap& to);
  static SLdrWaterNormalMap MakeCopy(const SLdrWaterNormalMap& from);
};
CHECK_SIZEOF(SLdrWaterNormalMap, 0x20);
