#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrVisorFlareMP1Runtime final : SGOComponentProperties {
  SLdrVisorFlareMP1Runtime();
  SLdrVisorFlareMP1Runtime(SLdrVisorFlareMP1Runtime&& other) = default;
  ~SLdrVisorFlareMP1Runtime() override;
  SLdrVisorFlareMP1Runtime& operator=(SLdrVisorFlareMP1Runtime&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrVisorFlareMP1Runtime& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrVisorFlareMP1Runtime& from, SLdrVisorFlareMP1Runtime& to);
  static SLdrVisorFlareMP1Runtime MakeCopy(const SLdrVisorFlareMP1Runtime& from);
};
CHECK_SIZEOF(SLdrVisorFlareMP1Runtime, 0x8);
