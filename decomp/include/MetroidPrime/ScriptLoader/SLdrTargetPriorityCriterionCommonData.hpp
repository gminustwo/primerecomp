#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTargetPriorityCriterionCommonData final {
  float mWeight;

  SLdrTargetPriorityCriterionCommonData();
  SLdrTargetPriorityCriterionCommonData(SLdrTargetPriorityCriterionCommonData&& other) = default;
  ~SLdrTargetPriorityCriterionCommonData();
  SLdrTargetPriorityCriterionCommonData& operator=(SLdrTargetPriorityCriterionCommonData&& other) = default;

  static void Load(SLdrTargetPriorityCriterionCommonData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetPriorityCriterionCommonData& from, SLdrTargetPriorityCriterionCommonData& to);
  static SLdrTargetPriorityCriterionCommonData MakeCopy(const SLdrTargetPriorityCriterionCommonData& from);
};
CHECK_SIZEOF(SLdrTargetPriorityCriterionCommonData, 0x4);
