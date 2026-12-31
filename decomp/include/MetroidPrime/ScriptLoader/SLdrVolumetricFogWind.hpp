#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrVolumetricFogWind final {
  CVector3f x0_;
  bool xc_;

  SLdrVolumetricFogWind();
  SLdrVolumetricFogWind(SLdrVolumetricFogWind&& other) = default;
  ~SLdrVolumetricFogWind();
  SLdrVolumetricFogWind& operator=(SLdrVolumetricFogWind&& other) = default;

  static void Load(SLdrVolumetricFogWind& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrVolumetricFogWind& from, SLdrVolumetricFogWind& to);
  static SLdrVolumetricFogWind MakeCopy(const SLdrVolumetricFogWind& from);
};
CHECK_SIZEOF(SLdrVolumetricFogWind, 0x10);
