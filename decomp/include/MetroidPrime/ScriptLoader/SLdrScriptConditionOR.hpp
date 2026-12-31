#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIScriptCondition.hpp"

class CScriptConditionOR;

struct SLdrScriptConditionOR final : SLdrIScriptCondition {
  TSLdrVector< rstl::rc_ptr< SLdrIScriptCondition > > mConditions;

  SLdrScriptConditionOR();
  SLdrScriptConditionOR(SLdrScriptConditionOR&& other) = default;
  ~SLdrScriptConditionOR() override;
  SLdrScriptConditionOR& operator=(SLdrScriptConditionOR&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IScriptCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrIScriptCondition >& self) const override;
  rstl::auto_ptr< CScriptConditionOR > BuildTypedef(const rstl::rc_ptr< SLdrScriptConditionOR >& self) const;

  static void Load(SLdrScriptConditionOR& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScriptConditionOR& from, SLdrScriptConditionOR& to);
  static SLdrScriptConditionOR MakeCopy(const SLdrScriptConditionOR& from);
};
CHECK_SIZEOF(SLdrScriptConditionOR, 0x30);
