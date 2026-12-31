#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVolumetricFogRegionTransitionOptions.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVolumetricFogRegionTransitionSelections.hpp"

struct SLdrVolumetricFogRegionTransition final : SGOComponentProperties {
  SLdrVolumetricFogRegionTransitionOptions mVolumetricFogRegionTransitionOptions;
  SLdrVolumetricFogRegionTransitionSelections mVolumetricFogRegionTransitionSelections;
  CMayaSpline mSpline;
  CColor4f x48_;
  float x58_;
  float x5c_;
  float x60_;
  float x64_;

  SLdrVolumetricFogRegionTransition();
  SLdrVolumetricFogRegionTransition(SLdrVolumetricFogRegionTransition&& other) = default;
  ~SLdrVolumetricFogRegionTransition() override;
  SLdrVolumetricFogRegionTransition& operator=(SLdrVolumetricFogRegionTransition&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrVolumetricFogRegionTransition& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrVolumetricFogRegionTransition& from, SLdrVolumetricFogRegionTransition& to);
  static SLdrVolumetricFogRegionTransition MakeCopy(const SLdrVolumetricFogRegionTransition& from);
};
CHECK_SIZEOF(SLdrVolumetricFogRegionTransition, 0x68);
