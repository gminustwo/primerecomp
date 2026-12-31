#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIScriptCondition.hpp"

class CScriptConditionAND;

struct SLdrScriptConditionAND final : SLdrIScriptCondition {
  TSLdrVector< rstl::rc_ptr< SLdrIScriptCondition > > mConditions;

  SLdrScriptConditionAND();
  SLdrScriptConditionAND(SLdrScriptConditionAND&& other) = default;
  ~SLdrScriptConditionAND() override;
  SLdrScriptConditionAND& operator=(SLdrScriptConditionAND&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IScriptCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrIScriptCondition >& self) const override;
  rstl::auto_ptr< CScriptConditionAND > BuildTypedef(const rstl::rc_ptr< SLdrScriptConditionAND >& self) const;

  static void Load(SLdrScriptConditionAND& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScriptConditionAND& from, SLdrScriptConditionAND& to);
  static SLdrScriptConditionAND MakeCopy(const SLdrScriptConditionAND& from);
};
CHECK_SIZEOF(SLdrScriptConditionAND, 0x30);
