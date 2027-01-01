#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIScriptCondition.hpp"

class CScriptConditionNOT;

struct SLdrScriptConditionNOT final : SLdrIScriptCondition {
  rstl::rc_ptr< STypedefInterfaceProperties > mCondition;

  SLdrScriptConditionNOT();
  SLdrScriptConditionNOT(SLdrScriptConditionNOT&& other) = default;
  ~SLdrScriptConditionNOT() override;
  SLdrScriptConditionNOT& operator=(SLdrScriptConditionNOT&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IScriptCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrIScriptCondition >& self) const override;
  rstl::auto_ptr< CScriptConditionNOT > BuildTypedef(const rstl::rc_ptr< SLdrScriptConditionNOT >& self) const;

  static void Load(SLdrScriptConditionNOT& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScriptConditionNOT& from, SLdrScriptConditionNOT& to);
  static SLdrScriptConditionNOT MakeCopy(const SLdrScriptConditionNOT& from);
};
CHECK_SIZEOF(SLdrScriptConditionNOT, 0x18);
