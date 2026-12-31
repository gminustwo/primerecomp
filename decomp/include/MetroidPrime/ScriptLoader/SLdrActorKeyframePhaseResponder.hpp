#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrActorKeyframePhaseResponder final : SGOComponentProperties {
  uint x8_;

  SLdrActorKeyframePhaseResponder();
  SLdrActorKeyframePhaseResponder(SLdrActorKeyframePhaseResponder&& other) = default;
  ~SLdrActorKeyframePhaseResponder() override;
  SLdrActorKeyframePhaseResponder& operator=(SLdrActorKeyframePhaseResponder&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrActorKeyframePhaseResponder& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrActorKeyframePhaseResponder& from, SLdrActorKeyframePhaseResponder& to);
  static SLdrActorKeyframePhaseResponder MakeCopy(const SLdrActorKeyframePhaseResponder& from);
};
CHECK_SIZEOF(SLdrActorKeyframePhaseResponder, 0x10);
