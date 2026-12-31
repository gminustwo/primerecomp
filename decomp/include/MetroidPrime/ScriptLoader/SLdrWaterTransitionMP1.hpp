#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWaterTransitionOptionsMP1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWaterTransitonSelectionsMP1.hpp"

struct SLdrWaterTransitionMP1 final : SGOComponentProperties {
  SLdrWaterTransitionOptionsMP1 mWaterTransitionOptionsMP1;
  SLdrWaterTransitonSelectionsMP1 mWaterTransitonSelectionsMP1;
  CMayaSpline mSpline;
  CColor4f x48_;
  CColor4f x58_;

  SLdrWaterTransitionMP1();
  SLdrWaterTransitionMP1(SLdrWaterTransitionMP1&& other) = default;
  ~SLdrWaterTransitionMP1() override;
  SLdrWaterTransitionMP1& operator=(SLdrWaterTransitionMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrWaterTransitionMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrWaterTransitionMP1& from, SLdrWaterTransitionMP1& to);
  static SLdrWaterTransitionMP1 MakeCopy(const SLdrWaterTransitionMP1& from);
};
CHECK_SIZEOF(SLdrWaterTransitionMP1, 0x68);
