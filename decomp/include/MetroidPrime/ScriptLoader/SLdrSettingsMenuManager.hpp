#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSettingsMenuManager final : SGOComponentProperties {
  SLdrSettingsMenuManager();
  SLdrSettingsMenuManager(SLdrSettingsMenuManager&& other) = default;
  ~SLdrSettingsMenuManager() override;
  SLdrSettingsMenuManager& operator=(SLdrSettingsMenuManager&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSettingsMenuManager& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSettingsMenuManager& from, SLdrSettingsMenuManager& to);
  static SLdrSettingsMenuManager MakeCopy(const SLdrSettingsMenuManager& from);
};
CHECK_SIZEOF(SLdrSettingsMenuManager, 0x8);
