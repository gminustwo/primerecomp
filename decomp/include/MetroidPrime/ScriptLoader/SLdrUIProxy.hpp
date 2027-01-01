#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrUIProxy final : SGOComponentProperties {
  SLdrUIProxy();
  SLdrUIProxy(SLdrUIProxy&& other) = default;
  ~SLdrUIProxy() override;
  SLdrUIProxy& operator=(SLdrUIProxy&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrUIProxy& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrUIProxy& from, SLdrUIProxy& to);
  static SLdrUIProxy MakeCopy(const SLdrUIProxy& from);
};
CHECK_SIZEOF(SLdrUIProxy, 0x8);
