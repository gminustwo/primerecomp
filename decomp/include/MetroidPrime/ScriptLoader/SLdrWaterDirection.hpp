#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrWaterDirection final {
  uint x0_;
  uint x4_;

  SLdrWaterDirection();
  SLdrWaterDirection(SLdrWaterDirection&& other) = default;
  ~SLdrWaterDirection();
  SLdrWaterDirection& operator=(SLdrWaterDirection&& other) = default;

  static void Load(SLdrWaterDirection& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrWaterDirection& from, SLdrWaterDirection& to);
  static SLdrWaterDirection MakeCopy(const SLdrWaterDirection& from);
};
CHECK_SIZEOF(SLdrWaterDirection, 0x8);
