#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFogVolumeFresnel final {
  float x0_;
  float x4_;
  bool x8_;

  SLdrFogVolumeFresnel();
  SLdrFogVolumeFresnel(SLdrFogVolumeFresnel&& other) = default;
  ~SLdrFogVolumeFresnel();
  SLdrFogVolumeFresnel& operator=(SLdrFogVolumeFresnel&& other) = default;

  static void Load(SLdrFogVolumeFresnel& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFogVolumeFresnel& from, SLdrFogVolumeFresnel& to);
  static SLdrFogVolumeFresnel MakeCopy(const SLdrFogVolumeFresnel& from);
};
CHECK_SIZEOF(SLdrFogVolumeFresnel, 0xc);
