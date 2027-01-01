#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrHeadTrackingConstraints final {
  float mUp;
  float mDown;
  float mSide;

  SLdrHeadTrackingConstraints();
  SLdrHeadTrackingConstraints(SLdrHeadTrackingConstraints&& other) = default;
  ~SLdrHeadTrackingConstraints();
  SLdrHeadTrackingConstraints& operator=(SLdrHeadTrackingConstraints&& other) = default;

  static void Load(SLdrHeadTrackingConstraints& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrHeadTrackingConstraints& from, SLdrHeadTrackingConstraints& to);
  static SLdrHeadTrackingConstraints MakeCopy(const SLdrHeadTrackingConstraints& from);
};
CHECK_SIZEOF(SLdrHeadTrackingConstraints, 0xc);
