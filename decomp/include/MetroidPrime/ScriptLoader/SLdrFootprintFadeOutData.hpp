#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFootprintFadeOutData final {
  float x0_;
  float x4_;

  SLdrFootprintFadeOutData();
  SLdrFootprintFadeOutData(SLdrFootprintFadeOutData&& other) = default;
  ~SLdrFootprintFadeOutData();
  SLdrFootprintFadeOutData& operator=(SLdrFootprintFadeOutData&& other) = default;

  static void Load(SLdrFootprintFadeOutData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFootprintFadeOutData& from, SLdrFootprintFadeOutData& to);
  static SLdrFootprintFadeOutData MakeCopy(const SLdrFootprintFadeOutData& from);
};
CHECK_SIZEOF(SLdrFootprintFadeOutData, 0x8);
