#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLightGroupProxy final : SGOComponentProperties {
  rstl::string x8_;

  SLdrLightGroupProxy();
  SLdrLightGroupProxy(SLdrLightGroupProxy&& other) = default;
  ~SLdrLightGroupProxy() override;
  SLdrLightGroupProxy& operator=(SLdrLightGroupProxy&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrLightGroupProxy& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLightGroupProxy& from, SLdrLightGroupProxy& to);
  static SLdrLightGroupProxy MakeCopy(const SLdrLightGroupProxy& from);
};
CHECK_SIZEOF(SLdrLightGroupProxy, 0x20);
