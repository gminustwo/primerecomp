#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFogVolumeTileOptions final {
  bool x0_;
  bool x1_;
  bool x2_;

  SLdrFogVolumeTileOptions();
  SLdrFogVolumeTileOptions(SLdrFogVolumeTileOptions&& other) = default;
  ~SLdrFogVolumeTileOptions();
  SLdrFogVolumeTileOptions& operator=(SLdrFogVolumeTileOptions&& other) = default;

  static void Load(SLdrFogVolumeTileOptions& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFogVolumeTileOptions& from, SLdrFogVolumeTileOptions& to);
  static SLdrFogVolumeTileOptions MakeCopy(const SLdrFogVolumeTileOptions& from);
};
CHECK_SIZEOF(SLdrFogVolumeTileOptions, 0x3);
