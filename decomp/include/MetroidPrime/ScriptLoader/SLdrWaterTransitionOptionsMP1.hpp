#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrWaterTransitionOptionsMP1 final {
  bool x0_;
  bool x1_;
  bool x2_;
  bool x3_;

  SLdrWaterTransitionOptionsMP1();
  SLdrWaterTransitionOptionsMP1(SLdrWaterTransitionOptionsMP1&& other) = default;
  ~SLdrWaterTransitionOptionsMP1();
  SLdrWaterTransitionOptionsMP1& operator=(SLdrWaterTransitionOptionsMP1&& other) = default;

  static void Load(SLdrWaterTransitionOptionsMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrWaterTransitionOptionsMP1& from, SLdrWaterTransitionOptionsMP1& to);
  static SLdrWaterTransitionOptionsMP1 MakeCopy(const SLdrWaterTransitionOptionsMP1& from);
};
CHECK_SIZEOF(SLdrWaterTransitionOptionsMP1, 0x4);
