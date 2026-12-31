#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrShadowMapDepthBias.hpp"
#include "MetroidPrime/ScriptLoader/SLdrShadowTextureResolutionAuto.hpp"

struct SLdrPointShadowMapData final {
  SLdrShadowTextureResolutionAuto mShadowTextureResolutionAuto;
  SLdrShadowMapDepthBias mShadowMapDepthBias;
  ELdrShadowTextureResolution mShadowTextureResolution;
  float x18_;
  ELdrShadowMapCullMode mShadowMapCullMode;
  bool x1d_;

  SLdrPointShadowMapData();
  SLdrPointShadowMapData(SLdrPointShadowMapData&& other) = default;
  ~SLdrPointShadowMapData();
  SLdrPointShadowMapData& operator=(SLdrPointShadowMapData&& other) = default;

  static void Load(SLdrPointShadowMapData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPointShadowMapData& from, SLdrPointShadowMapData& to);
  static SLdrPointShadowMapData MakeCopy(const SLdrPointShadowMapData& from);
};
CHECK_SIZEOF(SLdrPointShadowMapData, 0x20);
