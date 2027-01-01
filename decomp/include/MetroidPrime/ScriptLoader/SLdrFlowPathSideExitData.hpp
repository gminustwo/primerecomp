#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFlowPathSideExitData final {
  CMayaSpline mSpline;
  float x38_;
  float x3c_;
  float x40_;

  SLdrFlowPathSideExitData();
  SLdrFlowPathSideExitData(SLdrFlowPathSideExitData&& other) = default;
  ~SLdrFlowPathSideExitData();
  SLdrFlowPathSideExitData& operator=(SLdrFlowPathSideExitData&& other) = default;

  static void Load(SLdrFlowPathSideExitData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFlowPathSideExitData& from, SLdrFlowPathSideExitData& to);
  static SLdrFlowPathSideExitData MakeCopy(const SLdrFlowPathSideExitData& from);
};
CHECK_SIZEOF(SLdrFlowPathSideExitData, 0x48);
