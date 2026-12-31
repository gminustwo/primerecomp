#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFogVolumeFlags final {
  bool x0_;
  bool x1_;
  bool x2_;

  SLdrFogVolumeFlags();
  SLdrFogVolumeFlags(SLdrFogVolumeFlags&& other) = default;
  ~SLdrFogVolumeFlags();
  SLdrFogVolumeFlags& operator=(SLdrFogVolumeFlags&& other) = default;

  static void Load(SLdrFogVolumeFlags& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFogVolumeFlags& from, SLdrFogVolumeFlags& to);
  static SLdrFogVolumeFlags MakeCopy(const SLdrFogVolumeFlags& from);
};
CHECK_SIZEOF(SLdrFogVolumeFlags, 0x3);
