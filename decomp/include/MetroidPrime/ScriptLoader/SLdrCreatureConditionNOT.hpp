#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"

class CCreatureConditionNOT;

struct SLdrCreatureConditionNOT final : SLdrICreatureCondition {
  rstl::rc_ptr< STypedefInterfaceProperties > mCondition;

  SLdrCreatureConditionNOT();
  SLdrCreatureConditionNOT(SLdrCreatureConditionNOT&& other) = default;
  ~SLdrCreatureConditionNOT() override;
  SLdrCreatureConditionNOT& operator=(SLdrCreatureConditionNOT&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureCondition >& self) const override;
  rstl::auto_ptr< CCreatureConditionNOT > BuildTypedef(const rstl::rc_ptr< SLdrCreatureConditionNOT >& self) const;

  static void Load(SLdrCreatureConditionNOT& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureConditionNOT& from, SLdrCreatureConditionNOT& to);
  static SLdrCreatureConditionNOT MakeCopy(const SLdrCreatureConditionNOT& from);
};
CHECK_SIZEOF(SLdrCreatureConditionNOT, 0x18);
