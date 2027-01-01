#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrShadowMapDepthBias.hpp"

struct SLdrDirectionalShadowMapData final {
  TSLdrVector< float > x0_;
  SLdrShadowMapDepthBias mShadowMapDepthBias;
  ELdrShadowTextureResolution mShadowTextureResolution;
  ELdrShadowMapCullMode mShadowMapCullMode;
  float x38_;
  ELdrShadowMapCascadeCount mShadowMapCascadeCount;
  bool x3d_;

  SLdrDirectionalShadowMapData();
  SLdrDirectionalShadowMapData(SLdrDirectionalShadowMapData&& other) = default;
  ~SLdrDirectionalShadowMapData();
  SLdrDirectionalShadowMapData& operator=(SLdrDirectionalShadowMapData&& other) = default;

  static void Load(SLdrDirectionalShadowMapData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDirectionalShadowMapData& from, SLdrDirectionalShadowMapData& to);
  static SLdrDirectionalShadowMapData MakeCopy(const SLdrDirectionalShadowMapData& from);
};
CHECK_SIZEOF(SLdrDirectionalShadowMapData, 0x40);
