#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFlaahgraRendererMP1Runtime final : SGOComponentProperties {
  SLdrFlaahgraRendererMP1Runtime();
  SLdrFlaahgraRendererMP1Runtime(SLdrFlaahgraRendererMP1Runtime&& other) = default;
  ~SLdrFlaahgraRendererMP1Runtime() override;
  SLdrFlaahgraRendererMP1Runtime& operator=(SLdrFlaahgraRendererMP1Runtime&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrFlaahgraRendererMP1Runtime& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFlaahgraRendererMP1Runtime& from, SLdrFlaahgraRendererMP1Runtime& to);
  static SLdrFlaahgraRendererMP1Runtime MakeCopy(const SLdrFlaahgraRendererMP1Runtime& from);
};
CHECK_SIZEOF(SLdrFlaahgraRendererMP1Runtime, 0x8);
