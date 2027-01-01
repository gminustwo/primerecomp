#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSplineMotionPhaseResponder final : SGOComponentProperties {
  SLdrSplineMotionPhaseResponder();
  SLdrSplineMotionPhaseResponder(SLdrSplineMotionPhaseResponder&& other) = default;
  ~SLdrSplineMotionPhaseResponder() override;
  SLdrSplineMotionPhaseResponder& operator=(SLdrSplineMotionPhaseResponder&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSplineMotionPhaseResponder& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSplineMotionPhaseResponder& from, SLdrSplineMotionPhaseResponder& to);
  static SLdrSplineMotionPhaseResponder MakeCopy(const SLdrSplineMotionPhaseResponder& from);
};
CHECK_SIZEOF(SLdrSplineMotionPhaseResponder, 0x8);
