#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLightReflectionProbeInfluence final {
  float x0_;
  float x4_;
  float x8_;
  float xc_;
  bool x10_;

  SLdrLightReflectionProbeInfluence();
  SLdrLightReflectionProbeInfluence(SLdrLightReflectionProbeInfluence&& other) = default;
  ~SLdrLightReflectionProbeInfluence();
  SLdrLightReflectionProbeInfluence& operator=(SLdrLightReflectionProbeInfluence&& other) = default;

  static void Load(SLdrLightReflectionProbeInfluence& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLightReflectionProbeInfluence& from, SLdrLightReflectionProbeInfluence& to);
  static SLdrLightReflectionProbeInfluence MakeCopy(const SLdrLightReflectionProbeInfluence& from);
};
CHECK_SIZEOF(SLdrLightReflectionProbeInfluence, 0x14);
