#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAdapterManager final : SGOComponentProperties {
  SLdrAdapterManager();
  SLdrAdapterManager(SLdrAdapterManager&& other) = default;
  ~SLdrAdapterManager() override;
  SLdrAdapterManager& operator=(SLdrAdapterManager&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAdapterManager& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAdapterManager& from, SLdrAdapterManager& to);
  static SLdrAdapterManager MakeCopy(const SLdrAdapterManager& from);
};
CHECK_SIZEOF(SLdrAdapterManager, 0x8);
