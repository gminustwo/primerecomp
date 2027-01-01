#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"

class CCreatureConditionMovementContext;

struct SLdrCreatureConditionMovementContext final : SLdrICreatureCondition {
  ELdrMovementContext mMovementContext;

  SLdrCreatureConditionMovementContext();
  SLdrCreatureConditionMovementContext(SLdrCreatureConditionMovementContext&& other) = default;
  ~SLdrCreatureConditionMovementContext() override;
  SLdrCreatureConditionMovementContext& operator=(SLdrCreatureConditionMovementContext&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureCondition >& self) const override;
  rstl::auto_ptr< CCreatureConditionMovementContext > BuildTypedef(const rstl::rc_ptr< SLdrCreatureConditionMovementContext >& self) const;

  static void Load(SLdrCreatureConditionMovementContext& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureConditionMovementContext& from, SLdrCreatureConditionMovementContext& to);
  static SLdrCreatureConditionMovementContext MakeCopy(const SLdrCreatureConditionMovementContext& from);
};
CHECK_SIZEOF(SLdrCreatureConditionMovementContext, 0x10);
