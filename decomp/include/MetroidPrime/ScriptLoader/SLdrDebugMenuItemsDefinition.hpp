#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIDebugMenuData.hpp"

struct SLdrDebugMenuItemsDefinition final : SGOComponentProperties {
  TSLdrVector< rstl::rc_ptr< SLdrIDebugMenuData > > x8_;
  bool x30_;

  SLdrDebugMenuItemsDefinition();
  SLdrDebugMenuItemsDefinition(SLdrDebugMenuItemsDefinition&& other) = default;
  ~SLdrDebugMenuItemsDefinition() override;
  SLdrDebugMenuItemsDefinition& operator=(SLdrDebugMenuItemsDefinition&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrDebugMenuItemsDefinition& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDebugMenuItemsDefinition& from, SLdrDebugMenuItemsDefinition& to);
  static SLdrDebugMenuItemsDefinition MakeCopy(const SLdrDebugMenuItemsDefinition& from);
};
CHECK_SIZEOF(SLdrDebugMenuItemsDefinition, 0x38);
