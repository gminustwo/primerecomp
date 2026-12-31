#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLightShaftsCameraFollowParams final {
  float x0_;
  float x4_;
  bool x8_;

  SLdrLightShaftsCameraFollowParams();
  SLdrLightShaftsCameraFollowParams(SLdrLightShaftsCameraFollowParams&& other) = default;
  ~SLdrLightShaftsCameraFollowParams();
  SLdrLightShaftsCameraFollowParams& operator=(SLdrLightShaftsCameraFollowParams&& other) = default;

  static void Load(SLdrLightShaftsCameraFollowParams& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLightShaftsCameraFollowParams& from, SLdrLightShaftsCameraFollowParams& to);
  static SLdrLightShaftsCameraFollowParams MakeCopy(const SLdrLightShaftsCameraFollowParams& from);
};
CHECK_SIZEOF(SLdrLightShaftsCameraFollowParams, 0xc);
