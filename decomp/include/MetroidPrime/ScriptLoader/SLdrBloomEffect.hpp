#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrBloomEffect final : SGOComponentProperties {
  TSLdrVector< CColor4f > x8_;
  float x30_;

  SLdrBloomEffect();
  SLdrBloomEffect(SLdrBloomEffect&& other) = default;
  ~SLdrBloomEffect() override;
  SLdrBloomEffect& operator=(SLdrBloomEffect&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrBloomEffect& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrBloomEffect& from, SLdrBloomEffect& to);
  static SLdrBloomEffect MakeCopy(const SLdrBloomEffect& from);
};
CHECK_SIZEOF(SLdrBloomEffect, 0x38);
