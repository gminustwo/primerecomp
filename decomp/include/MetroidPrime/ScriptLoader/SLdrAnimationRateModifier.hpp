#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAnimationRateModifier final : SGOComponentProperties {
  CMayaSpline mSpline;

  SLdrAnimationRateModifier();
  SLdrAnimationRateModifier(SLdrAnimationRateModifier&& other) = default;
  ~SLdrAnimationRateModifier() override;
  SLdrAnimationRateModifier& operator=(SLdrAnimationRateModifier&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAnimationRateModifier& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAnimationRateModifier& from, SLdrAnimationRateModifier& to);
  static SLdrAnimationRateModifier MakeCopy(const SLdrAnimationRateModifier& from);
};
CHECK_SIZEOF(SLdrAnimationRateModifier, 0x40);
