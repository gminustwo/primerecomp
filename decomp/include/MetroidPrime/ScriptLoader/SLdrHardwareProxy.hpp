#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrHardwareProxy final : SGOComponentProperties {
  bool x8_;

  SLdrHardwareProxy();
  SLdrHardwareProxy(SLdrHardwareProxy&& other) = default;
  ~SLdrHardwareProxy() override;
  SLdrHardwareProxy& operator=(SLdrHardwareProxy&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrHardwareProxy& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrHardwareProxy& from, SLdrHardwareProxy& to);
  static SLdrHardwareProxy MakeCopy(const SLdrHardwareProxy& from);
};
CHECK_SIZEOF(SLdrHardwareProxy, 0x10);
