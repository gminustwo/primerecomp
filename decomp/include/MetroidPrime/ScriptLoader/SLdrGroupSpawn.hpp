#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSpawnOverride.hpp"

struct SLdrGroupSpawn final : SGOComponentProperties {
  SLdrSpawnOverride mSpawnOverride;
  bool x34_;

  SLdrGroupSpawn();
  SLdrGroupSpawn(SLdrGroupSpawn&& other) = default;
  ~SLdrGroupSpawn() override;
  SLdrGroupSpawn& operator=(SLdrGroupSpawn&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrGroupSpawn& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGroupSpawn& from, SLdrGroupSpawn& to);
  static SLdrGroupSpawn MakeCopy(const SLdrGroupSpawn& from);
};
CHECK_SIZEOF(SLdrGroupSpawn, 0x38);
