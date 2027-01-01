#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrExplosionData.hpp"

struct SLdrProjectileCollisionResponseData final {
  SLdrExplosionData mExplosionData;
  ELdrProjectileCollisionEntityTypeFilter mProjectileCollisionEntityTypeFilter;
  bool x3c_;

  SLdrProjectileCollisionResponseData();
  SLdrProjectileCollisionResponseData(SLdrProjectileCollisionResponseData&& other) = default;
  ~SLdrProjectileCollisionResponseData();
  SLdrProjectileCollisionResponseData& operator=(SLdrProjectileCollisionResponseData&& other) = default;

  static void Load(SLdrProjectileCollisionResponseData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrProjectileCollisionResponseData& from, SLdrProjectileCollisionResponseData& to);
  static SLdrProjectileCollisionResponseData MakeCopy(const SLdrProjectileCollisionResponseData& from);
};
CHECK_SIZEOF(SLdrProjectileCollisionResponseData, 0x40);
