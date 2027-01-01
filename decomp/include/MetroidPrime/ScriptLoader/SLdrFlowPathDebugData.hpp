#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFlowPathDebugData final {
  CColor4f x0_;
  float x10_;
  float x14_;
  float x18_;
  bool x1c_;
  bool x1d_;

  SLdrFlowPathDebugData();
  SLdrFlowPathDebugData(SLdrFlowPathDebugData&& other) = default;
  ~SLdrFlowPathDebugData();
  SLdrFlowPathDebugData& operator=(SLdrFlowPathDebugData&& other) = default;

  static void Load(SLdrFlowPathDebugData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFlowPathDebugData& from, SLdrFlowPathDebugData& to);
  static SLdrFlowPathDebugData MakeCopy(const SLdrFlowPathDebugData& from);
};
CHECK_SIZEOF(SLdrFlowPathDebugData, 0x20);
