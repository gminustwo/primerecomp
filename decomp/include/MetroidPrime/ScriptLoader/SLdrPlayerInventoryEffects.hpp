#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPlayerInventoryEffect.hpp"

struct SLdrPlayerInventoryEffects final : SGOComponentProperties {
  TSLdrVector< SLdrPlayerInventoryEffect > x8_;

  SLdrPlayerInventoryEffects();
  SLdrPlayerInventoryEffects(SLdrPlayerInventoryEffects&& other) = default;
  ~SLdrPlayerInventoryEffects() override;
  SLdrPlayerInventoryEffects& operator=(SLdrPlayerInventoryEffects&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPlayerInventoryEffects& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPlayerInventoryEffects& from, SLdrPlayerInventoryEffects& to);
  static SLdrPlayerInventoryEffects MakeCopy(const SLdrPlayerInventoryEffects& from);
};
CHECK_SIZEOF(SLdrPlayerInventoryEffects, 0x30);
