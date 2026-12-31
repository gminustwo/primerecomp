#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTargetSelectorActionListenerActionData final {
  float mMaxDistance;
  bool mTargetSource;
  bool mTargetItsTarget;

  SLdrTargetSelectorActionListenerActionData();
  SLdrTargetSelectorActionListenerActionData(SLdrTargetSelectorActionListenerActionData&& other) = default;
  ~SLdrTargetSelectorActionListenerActionData();
  SLdrTargetSelectorActionListenerActionData& operator=(SLdrTargetSelectorActionListenerActionData&& other) = default;

  static void Load(SLdrTargetSelectorActionListenerActionData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetSelectorActionListenerActionData& from, SLdrTargetSelectorActionListenerActionData& to);
  static SLdrTargetSelectorActionListenerActionData MakeCopy(const SLdrTargetSelectorActionListenerActionData& from);
};
CHECK_SIZEOF(SLdrTargetSelectorActionListenerActionData, 0x8);
