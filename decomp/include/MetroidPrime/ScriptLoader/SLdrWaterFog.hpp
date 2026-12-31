#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrWaterFog final {
  CColor4f x0_;
  float x10_;

  SLdrWaterFog();
  SLdrWaterFog(SLdrWaterFog&& other) = default;
  ~SLdrWaterFog();
  SLdrWaterFog& operator=(SLdrWaterFog&& other) = default;

  static void Load(SLdrWaterFog& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrWaterFog& from, SLdrWaterFog& to);
  static SLdrWaterFog MakeCopy(const SLdrWaterFog& from);
};
CHECK_SIZEOF(SLdrWaterFog, 0x14);
