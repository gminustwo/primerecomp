#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrOriginatorProxy final : SGOComponentProperties {
  SLdrOriginatorProxy();
  SLdrOriginatorProxy(SLdrOriginatorProxy&& other) = default;
  ~SLdrOriginatorProxy() override;
  SLdrOriginatorProxy& operator=(SLdrOriginatorProxy&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrOriginatorProxy& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrOriginatorProxy& from, SLdrOriginatorProxy& to);
  static SLdrOriginatorProxy MakeCopy(const SLdrOriginatorProxy& from);
};
CHECK_SIZEOF(SLdrOriginatorProxy, 0x8);
