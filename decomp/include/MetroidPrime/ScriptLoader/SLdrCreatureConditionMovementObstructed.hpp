#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"

class CCreatureConditionMovementObstructed;

struct SLdrCreatureConditionMovementObstructed final : SLdrICreatureCondition {
  SLdrCreatureConditionMovementObstructed();
  SLdrCreatureConditionMovementObstructed(SLdrCreatureConditionMovementObstructed&& other) = default;
  ~SLdrCreatureConditionMovementObstructed() override;
  SLdrCreatureConditionMovementObstructed& operator=(SLdrCreatureConditionMovementObstructed&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureCondition >& self) const override;
  rstl::auto_ptr< CCreatureConditionMovementObstructed > BuildTypedef(const rstl::rc_ptr< SLdrCreatureConditionMovementObstructed >& self) const;

  static void Load(SLdrCreatureConditionMovementObstructed& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureConditionMovementObstructed& from, SLdrCreatureConditionMovementObstructed& to);
  static SLdrCreatureConditionMovementObstructed MakeCopy(const SLdrCreatureConditionMovementObstructed& from);
};
CHECK_SIZEOF(SLdrCreatureConditionMovementObstructed, 0x8);
