#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFrontEndManager final : SGOComponentProperties {
  SLdrFrontEndManager();
  SLdrFrontEndManager(SLdrFrontEndManager&& other) = default;
  ~SLdrFrontEndManager() override;
  SLdrFrontEndManager& operator=(SLdrFrontEndManager&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrFrontEndManager& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFrontEndManager& from, SLdrFrontEndManager& to);
  static SLdrFrontEndManager MakeCopy(const SLdrFrontEndManager& from);
};
CHECK_SIZEOF(SLdrFrontEndManager, 0x8);
