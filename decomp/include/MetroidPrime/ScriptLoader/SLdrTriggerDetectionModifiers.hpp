#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTriggerDetectionModifiers final {
  bool x0_;
  bool x1_;
  bool x2_;

  SLdrTriggerDetectionModifiers();
  SLdrTriggerDetectionModifiers(SLdrTriggerDetectionModifiers&& other) = default;
  ~SLdrTriggerDetectionModifiers();
  SLdrTriggerDetectionModifiers& operator=(SLdrTriggerDetectionModifiers&& other) = default;

  static void Load(SLdrTriggerDetectionModifiers& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTriggerDetectionModifiers& from, SLdrTriggerDetectionModifiers& to);
  static SLdrTriggerDetectionModifiers MakeCopy(const SLdrTriggerDetectionModifiers& from);
};
CHECK_SIZEOF(SLdrTriggerDetectionModifiers, 0x3);
