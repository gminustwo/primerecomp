#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrShadowTextureResolutionAuto final {
  float x0_;
  ELdrShadowTextureResolution x4_;
  ELdrShadowTextureResolution x5_;

  SLdrShadowTextureResolutionAuto();
  SLdrShadowTextureResolutionAuto(SLdrShadowTextureResolutionAuto&& other) = default;
  ~SLdrShadowTextureResolutionAuto();
  SLdrShadowTextureResolutionAuto& operator=(SLdrShadowTextureResolutionAuto&& other) = default;

  static void Load(SLdrShadowTextureResolutionAuto& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrShadowTextureResolutionAuto& from, SLdrShadowTextureResolutionAuto& to);
  static SLdrShadowTextureResolutionAuto MakeCopy(const SLdrShadowTextureResolutionAuto& from);
};
CHECK_SIZEOF(SLdrShadowTextureResolutionAuto, 0x8);
