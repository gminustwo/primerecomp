#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITagCondition.hpp"

class CTagConditionAnd;

struct SLdrTagConditionAnd final : SLdrITagCondition {
  TSLdrVector< rstl::rc_ptr< SLdrITagCondition > > mConditions;
  bool mInvert;

  SLdrTagConditionAnd();
  SLdrTagConditionAnd(SLdrTagConditionAnd&& other) = default;
  ~SLdrTagConditionAnd() override;
  SLdrTagConditionAnd& operator=(SLdrTagConditionAnd&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ITagCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrITagCondition >& self) const override;
  rstl::auto_ptr< CTagConditionAnd > BuildTypedef(const rstl::rc_ptr< SLdrTagConditionAnd >& self) const;

  static void Load(SLdrTagConditionAnd& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTagConditionAnd& from, SLdrTagConditionAnd& to);
  static SLdrTagConditionAnd MakeCopy(const SLdrTagConditionAnd& from);
};
CHECK_SIZEOF(SLdrTagConditionAnd, 0x38);
