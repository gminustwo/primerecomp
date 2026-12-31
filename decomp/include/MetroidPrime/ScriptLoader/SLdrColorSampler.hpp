#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrColorSampler final : SGOComponentProperties {
  bool x8_;

  SLdrColorSampler();
  SLdrColorSampler(SLdrColorSampler&& other) = default;
  ~SLdrColorSampler() override;
  SLdrColorSampler& operator=(SLdrColorSampler&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrColorSampler& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrColorSampler& from, SLdrColorSampler& to);
  static SLdrColorSampler MakeCopy(const SLdrColorSampler& from);
};
CHECK_SIZEOF(SLdrColorSampler, 0x10);
