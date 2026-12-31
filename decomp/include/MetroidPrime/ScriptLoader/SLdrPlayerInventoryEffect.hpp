#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrExplosionData.hpp"

struct SLdrPlayerInventoryEffect final {
  CDataEnumValue x0_;
  SLdrExplosionData mExplosionData;
  float x3c_;

  SLdrPlayerInventoryEffect();
  SLdrPlayerInventoryEffect(SLdrPlayerInventoryEffect&& other) = default;
  ~SLdrPlayerInventoryEffect();
  SLdrPlayerInventoryEffect& operator=(SLdrPlayerInventoryEffect&& other) = default;

  static void Load(SLdrPlayerInventoryEffect& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPlayerInventoryEffect& from, SLdrPlayerInventoryEffect& to);
  static SLdrPlayerInventoryEffect MakeCopy(const SLdrPlayerInventoryEffect& from);
};
CHECK_SIZEOF(SLdrPlayerInventoryEffect, 0x40);
