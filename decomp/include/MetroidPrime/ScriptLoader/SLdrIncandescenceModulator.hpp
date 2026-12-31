#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrIncandescenceModulator final : SGOComponentProperties {
  CMayaSpline mSpline;

  SLdrIncandescenceModulator();
  SLdrIncandescenceModulator(SLdrIncandescenceModulator&& other) = default;
  ~SLdrIncandescenceModulator() override;
  SLdrIncandescenceModulator& operator=(SLdrIncandescenceModulator&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrIncandescenceModulator& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrIncandescenceModulator& from, SLdrIncandescenceModulator& to);
  static SLdrIncandescenceModulator MakeCopy(const SLdrIncandescenceModulator& from);
};
CHECK_SIZEOF(SLdrIncandescenceModulator, 0x40);
