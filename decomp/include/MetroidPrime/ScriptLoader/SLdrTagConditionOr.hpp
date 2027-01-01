#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITagCondition.hpp"

class CTagConditionOr;

struct SLdrTagConditionOr final : SLdrITagCondition {
  TSLdrVector< rstl::rc_ptr< SLdrITagCondition > > mConditions;
  bool mInvert;

  SLdrTagConditionOr();
  SLdrTagConditionOr(SLdrTagConditionOr&& other) = default;
  ~SLdrTagConditionOr() override;
  SLdrTagConditionOr& operator=(SLdrTagConditionOr&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ITagCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrITagCondition >& self) const override;
  rstl::auto_ptr< CTagConditionOr > BuildTypedef(const rstl::rc_ptr< SLdrTagConditionOr >& self) const;

  static void Load(SLdrTagConditionOr& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTagConditionOr& from, SLdrTagConditionOr& to);
  static SLdrTagConditionOr MakeCopy(const SLdrTagConditionOr& from);
};
CHECK_SIZEOF(SLdrTagConditionOr, 0x38);
