#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"

class CCreatureConditionMoveDirection;

struct SLdrCreatureConditionMoveDirection final : SLdrICreatureCondition {
  ELdrMovementDirection mMovementDirection;

  SLdrCreatureConditionMoveDirection();
  SLdrCreatureConditionMoveDirection(SLdrCreatureConditionMoveDirection&& other) = default;
  ~SLdrCreatureConditionMoveDirection() override;
  SLdrCreatureConditionMoveDirection& operator=(SLdrCreatureConditionMoveDirection&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureCondition >& self) const override;
  rstl::auto_ptr< CCreatureConditionMoveDirection > BuildTypedef(const rstl::rc_ptr< SLdrCreatureConditionMoveDirection >& self) const;

  static void Load(SLdrCreatureConditionMoveDirection& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureConditionMoveDirection& from, SLdrCreatureConditionMoveDirection& to);
  static SLdrCreatureConditionMoveDirection MakeCopy(const SLdrCreatureConditionMoveDirection& from);
};
CHECK_SIZEOF(SLdrCreatureConditionMoveDirection, 0x10);
