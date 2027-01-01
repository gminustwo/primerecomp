#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"

class CCreatureConditionAND;

struct SLdrCreatureConditionAND final : SLdrICreatureCondition {
  TSLdrVector< rstl::rc_ptr< SLdrICreatureCondition > > mConditions;

  SLdrCreatureConditionAND();
  SLdrCreatureConditionAND(SLdrCreatureConditionAND&& other) = default;
  ~SLdrCreatureConditionAND() override;
  SLdrCreatureConditionAND& operator=(SLdrCreatureConditionAND&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureCondition >& self) const override;
  rstl::auto_ptr< CCreatureConditionAND > BuildTypedef(const rstl::rc_ptr< SLdrCreatureConditionAND >& self) const;

  static void Load(SLdrCreatureConditionAND& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureConditionAND& from, SLdrCreatureConditionAND& to);
  static SLdrCreatureConditionAND MakeCopy(const SLdrCreatureConditionAND& from);
};
CHECK_SIZEOF(SLdrCreatureConditionAND, 0x30);
