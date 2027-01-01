#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrShadowMapDepthBias final {
  float x0_;
  float x4_;
  uint x8_;

  SLdrShadowMapDepthBias();
  SLdrShadowMapDepthBias(SLdrShadowMapDepthBias&& other) = default;
  ~SLdrShadowMapDepthBias();
  SLdrShadowMapDepthBias& operator=(SLdrShadowMapDepthBias&& other) = default;

  static void Load(SLdrShadowMapDepthBias& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrShadowMapDepthBias& from, SLdrShadowMapDepthBias& to);
  static SLdrShadowMapDepthBias MakeCopy(const SLdrShadowMapDepthBias& from);
};
CHECK_SIZEOF(SLdrShadowMapDepthBias, 0xc);
