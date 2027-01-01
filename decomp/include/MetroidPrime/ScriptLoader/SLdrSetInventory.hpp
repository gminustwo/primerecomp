#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSetInventory final : SGOComponentProperties {
  rstl::rc_ptr< STypedefInterfaceProperties > x8_;

  SLdrSetInventory();
  SLdrSetInventory(SLdrSetInventory&& other) = default;
  ~SLdrSetInventory() override;
  SLdrSetInventory& operator=(SLdrSetInventory&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSetInventory& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSetInventory& from, SLdrSetInventory& to);
  static SLdrSetInventory MakeCopy(const SLdrSetInventory& from);
};
CHECK_SIZEOF(SLdrSetInventory, 0x18);
