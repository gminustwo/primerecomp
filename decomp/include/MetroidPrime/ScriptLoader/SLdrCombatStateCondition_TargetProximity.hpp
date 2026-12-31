#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCombatStateConditionCommonData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICombatStateCondition.hpp"

class CCombatStateCondition_TargetProximity;

struct SLdrCombatStateCondition_TargetProximity final : SLdrICombatStateCondition {
  SLdrCombatStateConditionCommonData mCombatStateConditionCommonData;
  uint xc_;

  SLdrCombatStateCondition_TargetProximity();
  SLdrCombatStateCondition_TargetProximity(SLdrCombatStateCondition_TargetProximity&& other) = default;
  ~SLdrCombatStateCondition_TargetProximity() override;
  SLdrCombatStateCondition_TargetProximity& operator=(SLdrCombatStateCondition_TargetProximity&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICombatStateCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICombatStateCondition >& self) const override;
  rstl::auto_ptr< CCombatStateCondition_TargetProximity > BuildTypedef(const rstl::rc_ptr< SLdrCombatStateCondition_TargetProximity >& self) const;

  static void Load(SLdrCombatStateCondition_TargetProximity& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCombatStateCondition_TargetProximity& from, SLdrCombatStateCondition_TargetProximity& to);
  static SLdrCombatStateCondition_TargetProximity MakeCopy(const SLdrCombatStateCondition_TargetProximity& from);
};
CHECK_SIZEOF(SLdrCombatStateCondition_TargetProximity, 0x10);
