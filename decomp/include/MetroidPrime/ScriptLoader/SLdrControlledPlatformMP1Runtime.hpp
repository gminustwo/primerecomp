#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrControlledPlatformMP1Runtime final : SGOComponentProperties {
  SLdrControlledPlatformMP1Runtime();
  SLdrControlledPlatformMP1Runtime(SLdrControlledPlatformMP1Runtime&& other) = default;
  ~SLdrControlledPlatformMP1Runtime() override;
  SLdrControlledPlatformMP1Runtime& operator=(SLdrControlledPlatformMP1Runtime&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrControlledPlatformMP1Runtime& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControlledPlatformMP1Runtime& from, SLdrControlledPlatformMP1Runtime& to);
  static SLdrControlledPlatformMP1Runtime MakeCopy(const SLdrControlledPlatformMP1Runtime& from);
};
CHECK_SIZEOF(SLdrControlledPlatformMP1Runtime, 0x8);
