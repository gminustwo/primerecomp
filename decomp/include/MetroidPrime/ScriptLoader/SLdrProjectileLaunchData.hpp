#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrExplosionData.hpp"

struct SLdrProjectileLaunchData final {
  SLdrExplosionData mExplosionData;
  rstl::rc_ptr< STypedefInterfaceProperties > x38_;

  SLdrProjectileLaunchData();
  SLdrProjectileLaunchData(SLdrProjectileLaunchData&& other) = default;
  ~SLdrProjectileLaunchData();
  SLdrProjectileLaunchData& operator=(SLdrProjectileLaunchData&& other) = default;

  static void Load(SLdrProjectileLaunchData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrProjectileLaunchData& from, SLdrProjectileLaunchData& to);
  static SLdrProjectileLaunchData MakeCopy(const SLdrProjectileLaunchData& from);
};
CHECK_SIZEOF(SLdrProjectileLaunchData, 0x48);
