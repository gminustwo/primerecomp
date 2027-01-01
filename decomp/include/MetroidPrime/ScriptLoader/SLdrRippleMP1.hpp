#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRippleMP1 final : SGOComponentProperties {
  float mMagnitude;

  SLdrRippleMP1();
  SLdrRippleMP1(SLdrRippleMP1&& other) = default;
  ~SLdrRippleMP1() override;
  SLdrRippleMP1& operator=(SLdrRippleMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRippleMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRippleMP1& from, SLdrRippleMP1& to);
  static SLdrRippleMP1 MakeCopy(const SLdrRippleMP1& from);
};
CHECK_SIZEOF(SLdrRippleMP1, 0x10);
