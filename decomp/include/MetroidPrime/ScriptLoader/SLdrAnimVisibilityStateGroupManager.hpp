#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimVisibilityStateDataGroup.hpp"

struct SLdrAnimVisibilityStateGroupManager final : SGOComponentProperties {
  TSLdrVector< SLdrAnimVisibilityStateDataGroup > x8_;

  SLdrAnimVisibilityStateGroupManager();
  SLdrAnimVisibilityStateGroupManager(SLdrAnimVisibilityStateGroupManager&& other) = default;
  ~SLdrAnimVisibilityStateGroupManager() override;
  SLdrAnimVisibilityStateGroupManager& operator=(SLdrAnimVisibilityStateGroupManager&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAnimVisibilityStateGroupManager& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAnimVisibilityStateGroupManager& from, SLdrAnimVisibilityStateGroupManager& to);
  static SLdrAnimVisibilityStateGroupManager MakeCopy(const SLdrAnimVisibilityStateGroupManager& from);
};
CHECK_SIZEOF(SLdrAnimVisibilityStateGroupManager, 0x30);
