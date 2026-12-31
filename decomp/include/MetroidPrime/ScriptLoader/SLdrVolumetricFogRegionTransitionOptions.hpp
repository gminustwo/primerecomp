#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrVolumetricFogRegionTransitionOptions final {
  bool x0_;
  bool x1_;

  SLdrVolumetricFogRegionTransitionOptions();
  SLdrVolumetricFogRegionTransitionOptions(SLdrVolumetricFogRegionTransitionOptions&& other) = default;
  ~SLdrVolumetricFogRegionTransitionOptions();
  SLdrVolumetricFogRegionTransitionOptions& operator=(SLdrVolumetricFogRegionTransitionOptions&& other) = default;

  static void Load(SLdrVolumetricFogRegionTransitionOptions& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrVolumetricFogRegionTransitionOptions& from, SLdrVolumetricFogRegionTransitionOptions& to);
  static SLdrVolumetricFogRegionTransitionOptions MakeCopy(const SLdrVolumetricFogRegionTransitionOptions& from);
};
CHECK_SIZEOF(SLdrVolumetricFogRegionTransitionOptions, 0x2);
