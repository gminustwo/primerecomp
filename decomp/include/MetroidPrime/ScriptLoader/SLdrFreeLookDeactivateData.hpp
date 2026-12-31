#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFreeLookDeactivateData final {
  float mAngle;
  bool mCheckBothWays;

  SLdrFreeLookDeactivateData();
  SLdrFreeLookDeactivateData(SLdrFreeLookDeactivateData&& other) = default;
  ~SLdrFreeLookDeactivateData();
  SLdrFreeLookDeactivateData& operator=(SLdrFreeLookDeactivateData&& other) = default;

  static void Load(SLdrFreeLookDeactivateData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFreeLookDeactivateData& from, SLdrFreeLookDeactivateData& to);
  static SLdrFreeLookDeactivateData MakeCopy(const SLdrFreeLookDeactivateData& from);
};
CHECK_SIZEOF(SLdrFreeLookDeactivateData, 0x8);
