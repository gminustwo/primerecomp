#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWaterFlow.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWaterFog.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWaterNormalMap.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWaterProjectedLightmapData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWaterRainDropRippleData.hpp"

struct SLdrWaterMaterialData final {
  CColor4f x0_;
  SLdrWaterNormalMap mWaterNormalMap;
  SLdrWaterFog mWaterFog;
  SLdrWaterProjectedLightmapData mWaterProjectedLightmapData;
  SLdrWaterRainDropRippleData mWaterRainDropRippleData;
  SLdrWaterFlow mWaterFlow;
  float xf0_;
  float xf4_;
  float xf8_;
  float xfc_;
  float x100_;

  SLdrWaterMaterialData();
  SLdrWaterMaterialData(SLdrWaterMaterialData&& other) = default;
  ~SLdrWaterMaterialData();
  SLdrWaterMaterialData& operator=(SLdrWaterMaterialData&& other) = default;

  static void Load(SLdrWaterMaterialData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrWaterMaterialData& from, SLdrWaterMaterialData& to);
  static SLdrWaterMaterialData MakeCopy(const SLdrWaterMaterialData& from);
};
CHECK_SIZEOF(SLdrWaterMaterialData, 0x108);
