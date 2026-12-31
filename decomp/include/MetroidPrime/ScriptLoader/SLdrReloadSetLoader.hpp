#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrReloadSetLoader final : SGOComponentProperties {
  TSLdrVector< CGuid > x8_;

  SLdrReloadSetLoader();
  SLdrReloadSetLoader(SLdrReloadSetLoader&& other) = default;
  ~SLdrReloadSetLoader() override;
  SLdrReloadSetLoader& operator=(SLdrReloadSetLoader&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrReloadSetLoader& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrReloadSetLoader& from, SLdrReloadSetLoader& to);
  static SLdrReloadSetLoader MakeCopy(const SLdrReloadSetLoader& from);
};
CHECK_SIZEOF(SLdrReloadSetLoader, 0x30);
