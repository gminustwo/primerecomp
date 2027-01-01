#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTriggerMiscOptions final {
  bool x0_;
  bool x1_;
  bool x2_;

  SLdrTriggerMiscOptions();
  SLdrTriggerMiscOptions(SLdrTriggerMiscOptions&& other) = default;
  ~SLdrTriggerMiscOptions();
  SLdrTriggerMiscOptions& operator=(SLdrTriggerMiscOptions&& other) = default;

  static void Load(SLdrTriggerMiscOptions& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTriggerMiscOptions& from, SLdrTriggerMiscOptions& to);
  static SLdrTriggerMiscOptions MakeCopy(const SLdrTriggerMiscOptions& from);
};
CHECK_SIZEOF(SLdrTriggerMiscOptions, 0x3);
