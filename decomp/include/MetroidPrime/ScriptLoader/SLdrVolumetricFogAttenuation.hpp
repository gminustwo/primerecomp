#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrVolumetricFogAttenuation final {
  float x0_;
  float x4_;
  bool x8_;

  SLdrVolumetricFogAttenuation();
  SLdrVolumetricFogAttenuation(SLdrVolumetricFogAttenuation&& other) = default;
  ~SLdrVolumetricFogAttenuation();
  SLdrVolumetricFogAttenuation& operator=(SLdrVolumetricFogAttenuation&& other) = default;

  static void Load(SLdrVolumetricFogAttenuation& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrVolumetricFogAttenuation& from, SLdrVolumetricFogAttenuation& to);
  static SLdrVolumetricFogAttenuation MakeCopy(const SLdrVolumetricFogAttenuation& from);
};
CHECK_SIZEOF(SLdrVolumetricFogAttenuation, 0xc);
