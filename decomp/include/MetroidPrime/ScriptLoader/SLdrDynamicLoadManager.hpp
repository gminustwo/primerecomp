#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrDynamicLoadManager final : SGOComponentProperties {
  SLdrDynamicLoadManager();
  SLdrDynamicLoadManager(SLdrDynamicLoadManager&& other) = default;
  ~SLdrDynamicLoadManager() override;
  SLdrDynamicLoadManager& operator=(SLdrDynamicLoadManager&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrDynamicLoadManager& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDynamicLoadManager& from, SLdrDynamicLoadManager& to);
  static SLdrDynamicLoadManager MakeCopy(const SLdrDynamicLoadManager& from);
};
CHECK_SIZEOF(SLdrDynamicLoadManager, 0x8);
