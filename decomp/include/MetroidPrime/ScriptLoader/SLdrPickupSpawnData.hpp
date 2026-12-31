#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPickupSpawnData final {
  CObjectId x0_;
  CObjectId x10_;

  SLdrPickupSpawnData();
  SLdrPickupSpawnData(SLdrPickupSpawnData&& other) = default;
  ~SLdrPickupSpawnData();
  SLdrPickupSpawnData& operator=(SLdrPickupSpawnData&& other) = default;

  static void Load(SLdrPickupSpawnData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPickupSpawnData& from, SLdrPickupSpawnData& to);
  static SLdrPickupSpawnData MakeCopy(const SLdrPickupSpawnData& from);
};
CHECK_SIZEOF(SLdrPickupSpawnData, 0x20);
