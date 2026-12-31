#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIScriptCondition.hpp"

class CScriptConditionRelativeToOther;

struct SLdrScriptConditionRelativeToOther final : SLdrIScriptCondition {
  rstl::rc_ptr< STypedefInterfaceProperties > mCondition;

  SLdrScriptConditionRelativeToOther();
  SLdrScriptConditionRelativeToOther(SLdrScriptConditionRelativeToOther&& other) = default;
  ~SLdrScriptConditionRelativeToOther() override;
  SLdrScriptConditionRelativeToOther& operator=(SLdrScriptConditionRelativeToOther&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IScriptCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrIScriptCondition >& self) const override;
  rstl::auto_ptr< CScriptConditionRelativeToOther > BuildTypedef(const rstl::rc_ptr< SLdrScriptConditionRelativeToOther >& self) const;

  static void Load(SLdrScriptConditionRelativeToOther& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScriptConditionRelativeToOther& from, SLdrScriptConditionRelativeToOther& to);
  static SLdrScriptConditionRelativeToOther MakeCopy(const SLdrScriptConditionRelativeToOther& from);
};
CHECK_SIZEOF(SLdrScriptConditionRelativeToOther, 0x18);
