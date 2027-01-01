#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLevelDarkener final : SGOComponentProperties {
  CColor4f x8_;
  float x18_;
  bool x1c_;

  SLdrLevelDarkener();
  SLdrLevelDarkener(SLdrLevelDarkener&& other) = default;
  ~SLdrLevelDarkener() override;
  SLdrLevelDarkener& operator=(SLdrLevelDarkener&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrLevelDarkener& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLevelDarkener& from, SLdrLevelDarkener& to);
  static SLdrLevelDarkener MakeCopy(const SLdrLevelDarkener& from);
};
CHECK_SIZEOF(SLdrLevelDarkener, 0x20);
