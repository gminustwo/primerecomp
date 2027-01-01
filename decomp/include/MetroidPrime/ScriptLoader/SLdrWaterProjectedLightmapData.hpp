#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrWaterProjectedLightmapData final {
  CObjectId x0_;

  SLdrWaterProjectedLightmapData();
  SLdrWaterProjectedLightmapData(SLdrWaterProjectedLightmapData&& other) = default;
  ~SLdrWaterProjectedLightmapData();
  SLdrWaterProjectedLightmapData& operator=(SLdrWaterProjectedLightmapData&& other) = default;

  static void Load(SLdrWaterProjectedLightmapData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrWaterProjectedLightmapData& from, SLdrWaterProjectedLightmapData& to);
  static SLdrWaterProjectedLightmapData MakeCopy(const SLdrWaterProjectedLightmapData& from);
};
CHECK_SIZEOF(SLdrWaterProjectedLightmapData, 0x10);
