#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"

class CCreatureConditionGrabbedTarget;

struct SLdrCreatureConditionGrabbedTarget final : SLdrICreatureCondition {
  SLdrCreatureConditionGrabbedTarget();
  SLdrCreatureConditionGrabbedTarget(SLdrCreatureConditionGrabbedTarget&& other) = default;
  ~SLdrCreatureConditionGrabbedTarget() override;
  SLdrCreatureConditionGrabbedTarget& operator=(SLdrCreatureConditionGrabbedTarget&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureCondition >& self) const override;
  rstl::auto_ptr< CCreatureConditionGrabbedTarget > BuildTypedef(const rstl::rc_ptr< SLdrCreatureConditionGrabbedTarget >& self) const;

  static void Load(SLdrCreatureConditionGrabbedTarget& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureConditionGrabbedTarget& from, SLdrCreatureConditionGrabbedTarget& to);
  static SLdrCreatureConditionGrabbedTarget MakeCopy(const SLdrCreatureConditionGrabbedTarget& from);
};
CHECK_SIZEOF(SLdrCreatureConditionGrabbedTarget, 0x8);
