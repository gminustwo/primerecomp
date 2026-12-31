#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFlowPathTransitionData final {
  float x0_;
  float x4_;
  float x8_;
  float xc_;

  SLdrFlowPathTransitionData();
  SLdrFlowPathTransitionData(SLdrFlowPathTransitionData&& other) = default;
  ~SLdrFlowPathTransitionData();
  SLdrFlowPathTransitionData& operator=(SLdrFlowPathTransitionData&& other) = default;

  static void Load(SLdrFlowPathTransitionData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFlowPathTransitionData& from, SLdrFlowPathTransitionData& to);
  static SLdrFlowPathTransitionData MakeCopy(const SLdrFlowPathTransitionData& from);
};
CHECK_SIZEOF(SLdrFlowPathTransitionData, 0x10);
