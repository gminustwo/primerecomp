#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrInventoryItemSettings.hpp"

struct SLdrInventoryInitializer final : SGOComponentProperties {
  TSLdrVector< SLdrInventoryItemSettings > x8_;

  SLdrInventoryInitializer();
  SLdrInventoryInitializer(SLdrInventoryInitializer&& other) = default;
  ~SLdrInventoryInitializer() override;
  SLdrInventoryInitializer& operator=(SLdrInventoryInitializer&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrInventoryInitializer& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrInventoryInitializer& from, SLdrInventoryInitializer& to);
  static SLdrInventoryInitializer MakeCopy(const SLdrInventoryInitializer& from);
};
CHECK_SIZEOF(SLdrInventoryInitializer, 0x30);
