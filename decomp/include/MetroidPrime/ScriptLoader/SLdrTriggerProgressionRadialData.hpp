#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTriggerProgressionRadialData final {
  uint x0_;

  SLdrTriggerProgressionRadialData();
  SLdrTriggerProgressionRadialData(SLdrTriggerProgressionRadialData&& other) = default;
  ~SLdrTriggerProgressionRadialData();
  SLdrTriggerProgressionRadialData& operator=(SLdrTriggerProgressionRadialData&& other) = default;

  static void Load(SLdrTriggerProgressionRadialData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTriggerProgressionRadialData& from, SLdrTriggerProgressionRadialData& to);
  static SLdrTriggerProgressionRadialData MakeCopy(const SLdrTriggerProgressionRadialData& from);
};
CHECK_SIZEOF(SLdrTriggerProgressionRadialData, 0x4);
