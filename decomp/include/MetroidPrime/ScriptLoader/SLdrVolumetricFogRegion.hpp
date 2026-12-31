#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrVolumetricFogRegion final : SGOComponentProperties {
  CColor4f x8_;
  ELdrVolumetricFogRegionMode mVolumetricFogRegionMode;
  float x1c_;
  float x20_;
  float x24_;
  float x28_;
  float x2c_;
  ELdrVolumetricFogFluidVisibility mVolumetricFogFluidVisibility;

  SLdrVolumetricFogRegion();
  SLdrVolumetricFogRegion(SLdrVolumetricFogRegion&& other) = default;
  ~SLdrVolumetricFogRegion() override;
  SLdrVolumetricFogRegion& operator=(SLdrVolumetricFogRegion&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrVolumetricFogRegion& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrVolumetricFogRegion& from, SLdrVolumetricFogRegion& to);
  static SLdrVolumetricFogRegion MakeCopy(const SLdrVolumetricFogRegion& from);
};
CHECK_SIZEOF(SLdrVolumetricFogRegion, 0x38);
