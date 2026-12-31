#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPlayerRespawnData.hpp"

struct SLdrPlayerRespawn final : SGOComponentProperties {
  SLdrPlayerRespawnData mPlayerRespawnData;
  TSLdrVector< CGuid > x20_;
  float x48_;
  bool x4c_;
  bool x4d_;
  bool x4e_;

  SLdrPlayerRespawn();
  SLdrPlayerRespawn(SLdrPlayerRespawn&& other) = default;
  ~SLdrPlayerRespawn() override;
  SLdrPlayerRespawn& operator=(SLdrPlayerRespawn&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPlayerRespawn& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPlayerRespawn& from, SLdrPlayerRespawn& to);
  static SLdrPlayerRespawn MakeCopy(const SLdrPlayerRespawn& from);
};
CHECK_SIZEOF(SLdrPlayerRespawn, 0x50);
