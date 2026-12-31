#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITagCondition.hpp"

class CTagConditionHasAll;

struct SLdrTagConditionHasAll final : SLdrITagCondition {
  TSLdrVector< CDataEnumValue > mTags;
  bool mInvert;

  SLdrTagConditionHasAll();
  SLdrTagConditionHasAll(SLdrTagConditionHasAll&& other) = default;
  ~SLdrTagConditionHasAll() override;
  SLdrTagConditionHasAll& operator=(SLdrTagConditionHasAll&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ITagCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrITagCondition >& self) const override;
  rstl::auto_ptr< CTagConditionHasAll > BuildTypedef(const rstl::rc_ptr< SLdrTagConditionHasAll >& self) const;

  static void Load(SLdrTagConditionHasAll& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTagConditionHasAll& from, SLdrTagConditionHasAll& to);
  static SLdrTagConditionHasAll MakeCopy(const SLdrTagConditionHasAll& from);
};
CHECK_SIZEOF(SLdrTagConditionHasAll, 0x38);
