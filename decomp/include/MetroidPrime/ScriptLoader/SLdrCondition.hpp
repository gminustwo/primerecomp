#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIScriptCondition.hpp"

struct SLdrCondition final : SGOComponentProperties {
  TSLdrVector< rstl::rc_ptr< SLdrIScriptCondition > > x8_;
  ELdrConditionEntity x30_;
  ELdrConditionEntity x34_;

  SLdrCondition();
  SLdrCondition(SLdrCondition&& other) = default;
  ~SLdrCondition() override;
  SLdrCondition& operator=(SLdrCondition&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCondition& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCondition& from, SLdrCondition& to);
  static SLdrCondition MakeCopy(const SLdrCondition& from);
};
CHECK_SIZEOF(SLdrCondition, 0x38);
