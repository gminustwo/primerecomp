#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"

class CCreatureConditionLineOfSight;

struct SLdrCreatureConditionLineOfSight final : SLdrICreatureCondition {
  float mMinTime;

  SLdrCreatureConditionLineOfSight();
  SLdrCreatureConditionLineOfSight(SLdrCreatureConditionLineOfSight&& other) = default;
  ~SLdrCreatureConditionLineOfSight() override;
  SLdrCreatureConditionLineOfSight& operator=(SLdrCreatureConditionLineOfSight&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureCondition >& self) const override;
  rstl::auto_ptr< CCreatureConditionLineOfSight > BuildTypedef(const rstl::rc_ptr< SLdrCreatureConditionLineOfSight >& self) const;

  static void Load(SLdrCreatureConditionLineOfSight& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureConditionLineOfSight& from, SLdrCreatureConditionLineOfSight& to);
  static SLdrCreatureConditionLineOfSight MakeCopy(const SLdrCreatureConditionLineOfSight& from);
};
CHECK_SIZEOF(SLdrCreatureConditionLineOfSight, 0x10);
