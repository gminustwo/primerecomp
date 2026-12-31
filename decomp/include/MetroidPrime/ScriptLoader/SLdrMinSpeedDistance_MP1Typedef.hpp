#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrMinSpeedDistance_MP1Typedef final {
  float mDistance;
  bool mOverride;

  SLdrMinSpeedDistance_MP1Typedef();
  SLdrMinSpeedDistance_MP1Typedef(SLdrMinSpeedDistance_MP1Typedef&& other) = default;
  ~SLdrMinSpeedDistance_MP1Typedef();
  SLdrMinSpeedDistance_MP1Typedef& operator=(SLdrMinSpeedDistance_MP1Typedef&& other) = default;

  static void Load(SLdrMinSpeedDistance_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMinSpeedDistance_MP1Typedef& from, SLdrMinSpeedDistance_MP1Typedef& to);
  static SLdrMinSpeedDistance_MP1Typedef MakeCopy(const SLdrMinSpeedDistance_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrMinSpeedDistance_MP1Typedef, 0x8);
