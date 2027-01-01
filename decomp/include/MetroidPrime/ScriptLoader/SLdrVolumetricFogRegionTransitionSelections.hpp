#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrVolumetricFogRegionTransitionSelections final {
  bool x0_;
  bool x1_;
  bool x2_;
  bool x3_;

  SLdrVolumetricFogRegionTransitionSelections();
  SLdrVolumetricFogRegionTransitionSelections(SLdrVolumetricFogRegionTransitionSelections&& other) = default;
  ~SLdrVolumetricFogRegionTransitionSelections();
  SLdrVolumetricFogRegionTransitionSelections& operator=(SLdrVolumetricFogRegionTransitionSelections&& other) = default;

  static void Load(SLdrVolumetricFogRegionTransitionSelections& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrVolumetricFogRegionTransitionSelections& from, SLdrVolumetricFogRegionTransitionSelections& to);
  static SLdrVolumetricFogRegionTransitionSelections MakeCopy(const SLdrVolumetricFogRegionTransitionSelections& from);
};
CHECK_SIZEOF(SLdrVolumetricFogRegionTransitionSelections, 0x4);
