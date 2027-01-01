#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrProjectedShadowDataMP1 final {
  int x0_;
  float x4_;

  SLdrProjectedShadowDataMP1();
  SLdrProjectedShadowDataMP1(SLdrProjectedShadowDataMP1&& other) = default;
  ~SLdrProjectedShadowDataMP1();
  SLdrProjectedShadowDataMP1& operator=(SLdrProjectedShadowDataMP1&& other) = default;

  static void Load(SLdrProjectedShadowDataMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrProjectedShadowDataMP1& from, SLdrProjectedShadowDataMP1& to);
  static SLdrProjectedShadowDataMP1 MakeCopy(const SLdrProjectedShadowDataMP1& from);
};
CHECK_SIZEOF(SLdrProjectedShadowDataMP1, 0x8);
