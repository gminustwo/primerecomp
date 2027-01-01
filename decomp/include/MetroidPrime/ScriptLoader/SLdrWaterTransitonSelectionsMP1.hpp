#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrWaterTransitonSelectionsMP1 final {
  bool x0_;
  bool x1_;

  SLdrWaterTransitonSelectionsMP1();
  SLdrWaterTransitonSelectionsMP1(SLdrWaterTransitonSelectionsMP1&& other) = default;
  ~SLdrWaterTransitonSelectionsMP1();
  SLdrWaterTransitonSelectionsMP1& operator=(SLdrWaterTransitonSelectionsMP1&& other) = default;

  static void Load(SLdrWaterTransitonSelectionsMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrWaterTransitonSelectionsMP1& from, SLdrWaterTransitonSelectionsMP1& to);
  static SLdrWaterTransitonSelectionsMP1 MakeCopy(const SLdrWaterTransitonSelectionsMP1& from);
};
CHECK_SIZEOF(SLdrWaterTransitonSelectionsMP1, 0x2);
