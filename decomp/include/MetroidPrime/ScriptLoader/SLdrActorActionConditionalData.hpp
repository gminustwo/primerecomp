#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrActorActionConditionalData final {
  int mActionIndex;
  uint mCondition;

  SLdrActorActionConditionalData();
  SLdrActorActionConditionalData(SLdrActorActionConditionalData&& other) = default;
  ~SLdrActorActionConditionalData();
  SLdrActorActionConditionalData& operator=(SLdrActorActionConditionalData&& other) = default;

  static void Load(SLdrActorActionConditionalData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrActorActionConditionalData& from, SLdrActorActionConditionalData& to);
  static SLdrActorActionConditionalData MakeCopy(const SLdrActorActionConditionalData& from);
};
CHECK_SIZEOF(SLdrActorActionConditionalData, 0x8);
