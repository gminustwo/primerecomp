#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"

class CCreatureConditionTargetVelocity;

struct SLdrCreatureConditionTargetVelocity final : SLdrICreatureCondition {
  ELdrCreatureCondition_TargetVelocityQuery mCreatureCondition_TargetVelocityQuery;
  float mMaxAngle;

  SLdrCreatureConditionTargetVelocity();
  SLdrCreatureConditionTargetVelocity(SLdrCreatureConditionTargetVelocity&& other) = default;
  ~SLdrCreatureConditionTargetVelocity() override;
  SLdrCreatureConditionTargetVelocity& operator=(SLdrCreatureConditionTargetVelocity&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureCondition >& self) const override;
  rstl::auto_ptr< CCreatureConditionTargetVelocity > BuildTypedef(const rstl::rc_ptr< SLdrCreatureConditionTargetVelocity >& self) const;

  static void Load(SLdrCreatureConditionTargetVelocity& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureConditionTargetVelocity& from, SLdrCreatureConditionTargetVelocity& to);
  static SLdrCreatureConditionTargetVelocity MakeCopy(const SLdrCreatureConditionTargetVelocity& from);
};
CHECK_SIZEOF(SLdrCreatureConditionTargetVelocity, 0x10);
