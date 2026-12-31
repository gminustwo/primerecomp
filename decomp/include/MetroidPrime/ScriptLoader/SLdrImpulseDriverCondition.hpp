#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrImpulseDriverCondition final {
  float mThreshold;
  ELdrImpulseDriverConditionThresholdDirection mImpulseDriverConditionThresholdDirection;

  SLdrImpulseDriverCondition();
  SLdrImpulseDriverCondition(SLdrImpulseDriverCondition&& other) = default;
  ~SLdrImpulseDriverCondition();
  SLdrImpulseDriverCondition& operator=(SLdrImpulseDriverCondition&& other) = default;

  static void Load(SLdrImpulseDriverCondition& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrImpulseDriverCondition& from, SLdrImpulseDriverCondition& to);
  static SLdrImpulseDriverCondition MakeCopy(const SLdrImpulseDriverCondition& from);
};
CHECK_SIZEOF(SLdrImpulseDriverCondition, 0x8);
