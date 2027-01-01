#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrShadowMapDepthBias.hpp"
#include "MetroidPrime/ScriptLoader/SLdrShadowTextureResolutionAuto.hpp"

struct SLdrSpotShadowMapData final {
  SLdrShadowTextureResolutionAuto mShadowTextureResolutionAuto;
  SLdrShadowMapDepthBias mShadowMapDepthBias;
  ELdrShadowTextureResolution mShadowTextureResolution;
  float x18_;
  ELdrShadowMapCullMode mShadowMapCullMode;
  bool x1d_;

  SLdrSpotShadowMapData();
  SLdrSpotShadowMapData(SLdrSpotShadowMapData&& other) = default;
  ~SLdrSpotShadowMapData();
  SLdrSpotShadowMapData& operator=(SLdrSpotShadowMapData&& other) = default;

  static void Load(SLdrSpotShadowMapData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSpotShadowMapData& from, SLdrSpotShadowMapData& to);
  static SLdrSpotShadowMapData MakeCopy(const SLdrSpotShadowMapData& from);
};
CHECK_SIZEOF(SLdrSpotShadowMapData, 0x20);
