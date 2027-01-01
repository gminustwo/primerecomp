#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITargetPriorityCriterion.hpp"

struct SLdrTargetPriorityCriteria final {
  TSLdrVector< rstl::rc_ptr< SLdrITargetPriorityCriterion > > x0_;

  SLdrTargetPriorityCriteria();
  SLdrTargetPriorityCriteria(SLdrTargetPriorityCriteria&& other) = default;
  ~SLdrTargetPriorityCriteria();
  SLdrTargetPriorityCriteria& operator=(SLdrTargetPriorityCriteria&& other) = default;

  static void Load(SLdrTargetPriorityCriteria& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetPriorityCriteria& from, SLdrTargetPriorityCriteria& to);
  static SLdrTargetPriorityCriteria MakeCopy(const SLdrTargetPriorityCriteria& from);
};
CHECK_SIZEOF(SLdrTargetPriorityCriteria, 0x28);
