#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrScriptedMotionPhaseResponder final : SGOComponentProperties {
  SLdrScriptedMotionPhaseResponder();
  SLdrScriptedMotionPhaseResponder(SLdrScriptedMotionPhaseResponder&& other) = default;
  ~SLdrScriptedMotionPhaseResponder() override;
  SLdrScriptedMotionPhaseResponder& operator=(SLdrScriptedMotionPhaseResponder&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrScriptedMotionPhaseResponder& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScriptedMotionPhaseResponder& from, SLdrScriptedMotionPhaseResponder& to);
  static SLdrScriptedMotionPhaseResponder MakeCopy(const SLdrScriptedMotionPhaseResponder& from);
};
CHECK_SIZEOF(SLdrScriptedMotionPhaseResponder, 0x8);
