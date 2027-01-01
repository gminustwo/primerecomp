#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrDepthBiasOverride final {
  uint x0_;

  SLdrDepthBiasOverride();
  SLdrDepthBiasOverride(SLdrDepthBiasOverride&& other) = default;
  ~SLdrDepthBiasOverride();
  SLdrDepthBiasOverride& operator=(SLdrDepthBiasOverride&& other) = default;

  static void Load(SLdrDepthBiasOverride& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDepthBiasOverride& from, SLdrDepthBiasOverride& to);
  static SLdrDepthBiasOverride MakeCopy(const SLdrDepthBiasOverride& from);
};
CHECK_SIZEOF(SLdrDepthBiasOverride, 0x4);
