#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCausticVolumeAttenuation final {
  float x0_;
  float x4_;
  float x8_;
  float xc_;
  float x10_;
  float x14_;

  SLdrCausticVolumeAttenuation();
  SLdrCausticVolumeAttenuation(SLdrCausticVolumeAttenuation&& other) = default;
  ~SLdrCausticVolumeAttenuation();
  SLdrCausticVolumeAttenuation& operator=(SLdrCausticVolumeAttenuation&& other) = default;

  static void Load(SLdrCausticVolumeAttenuation& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCausticVolumeAttenuation& from, SLdrCausticVolumeAttenuation& to);
  static SLdrCausticVolumeAttenuation MakeCopy(const SLdrCausticVolumeAttenuation& from);
};
CHECK_SIZEOF(SLdrCausticVolumeAttenuation, 0x18);
