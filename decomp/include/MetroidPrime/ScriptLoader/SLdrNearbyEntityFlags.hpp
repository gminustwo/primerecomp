#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrNearbyEntityFlags final {
  bool mCreatures;
  bool mPlayer;
  bool mProjectiles;

  SLdrNearbyEntityFlags();
  SLdrNearbyEntityFlags(SLdrNearbyEntityFlags&& other) = default;
  ~SLdrNearbyEntityFlags();
  SLdrNearbyEntityFlags& operator=(SLdrNearbyEntityFlags&& other) = default;

  static void Load(SLdrNearbyEntityFlags& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrNearbyEntityFlags& from, SLdrNearbyEntityFlags& to);
  static SLdrNearbyEntityFlags MakeCopy(const SLdrNearbyEntityFlags& from);
};
CHECK_SIZEOF(SLdrNearbyEntityFlags, 0x3);
