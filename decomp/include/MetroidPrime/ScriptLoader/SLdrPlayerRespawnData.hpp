#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPlayerRespawnData final {
  float x0_;
  float x4_;
  float x8_;
  float xc_;
  bool x10_;

  SLdrPlayerRespawnData();
  SLdrPlayerRespawnData(SLdrPlayerRespawnData&& other) = default;
  ~SLdrPlayerRespawnData();
  SLdrPlayerRespawnData& operator=(SLdrPlayerRespawnData&& other) = default;

  static void Load(SLdrPlayerRespawnData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPlayerRespawnData& from, SLdrPlayerRespawnData& to);
  static SLdrPlayerRespawnData MakeCopy(const SLdrPlayerRespawnData& from);
};
CHECK_SIZEOF(SLdrPlayerRespawnData, 0x14);
