#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFlowPathEntryData final {
  CMayaSpline mSpline;
  bool x38_;

  SLdrFlowPathEntryData();
  SLdrFlowPathEntryData(SLdrFlowPathEntryData&& other) = default;
  ~SLdrFlowPathEntryData();
  SLdrFlowPathEntryData& operator=(SLdrFlowPathEntryData&& other) = default;

  static void Load(SLdrFlowPathEntryData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFlowPathEntryData& from, SLdrFlowPathEntryData& to);
  static SLdrFlowPathEntryData MakeCopy(const SLdrFlowPathEntryData& from);
};
CHECK_SIZEOF(SLdrFlowPathEntryData, 0x40);
