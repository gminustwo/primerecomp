#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTimerAnimationGridParamProvider final : SGOComponentProperties {
  SLdrTimerAnimationGridParamProvider();
  SLdrTimerAnimationGridParamProvider(SLdrTimerAnimationGridParamProvider&& other) = default;
  ~SLdrTimerAnimationGridParamProvider() override;
  SLdrTimerAnimationGridParamProvider& operator=(SLdrTimerAnimationGridParamProvider&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrTimerAnimationGridParamProvider& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTimerAnimationGridParamProvider& from, SLdrTimerAnimationGridParamProvider& to);
  static SLdrTimerAnimationGridParamProvider MakeCopy(const SLdrTimerAnimationGridParamProvider& from);
};
CHECK_SIZEOF(SLdrTimerAnimationGridParamProvider, 0x8);
