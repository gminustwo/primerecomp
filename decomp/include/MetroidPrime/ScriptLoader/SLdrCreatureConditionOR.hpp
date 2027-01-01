#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"

class CCreatureConditionOR;

struct SLdrCreatureConditionOR final : SLdrICreatureCondition {
  TSLdrVector< rstl::rc_ptr< SLdrICreatureCondition > > mConditions;

  SLdrCreatureConditionOR();
  SLdrCreatureConditionOR(SLdrCreatureConditionOR&& other) = default;
  ~SLdrCreatureConditionOR() override;
  SLdrCreatureConditionOR& operator=(SLdrCreatureConditionOR&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureCondition >& self) const override;
  rstl::auto_ptr< CCreatureConditionOR > BuildTypedef(const rstl::rc_ptr< SLdrCreatureConditionOR >& self) const;

  static void Load(SLdrCreatureConditionOR& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureConditionOR& from, SLdrCreatureConditionOR& to);
  static SLdrCreatureConditionOR MakeCopy(const SLdrCreatureConditionOR& from);
};
CHECK_SIZEOF(SLdrCreatureConditionOR, 0x30);
