#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCombatStateConditionCommonData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICombatStateCondition.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMinMaxInteger.hpp"

class CCombatStateCondition_EnemyCountAndProximity;

struct SLdrCombatStateCondition_EnemyCountAndProximity final : SLdrICombatStateCondition {
  SLdrCombatStateConditionCommonData mCombatStateConditionCommonData;
  SLdrMinMaxInteger mMinMaxInteger;
  float mProximity;
  bool mCheckProximity;

  SLdrCombatStateCondition_EnemyCountAndProximity();
  SLdrCombatStateCondition_EnemyCountAndProximity(SLdrCombatStateCondition_EnemyCountAndProximity&& other) = default;
  ~SLdrCombatStateCondition_EnemyCountAndProximity() override;
  SLdrCombatStateCondition_EnemyCountAndProximity& operator=(SLdrCombatStateCondition_EnemyCountAndProximity&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICombatStateCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICombatStateCondition >& self) const override;
  rstl::auto_ptr< CCombatStateCondition_EnemyCountAndProximity > BuildTypedef(const rstl::rc_ptr< SLdrCombatStateCondition_EnemyCountAndProximity >& self) const;

  static void Load(SLdrCombatStateCondition_EnemyCountAndProximity& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCombatStateCondition_EnemyCountAndProximity& from, SLdrCombatStateCondition_EnemyCountAndProximity& to);
  static SLdrCombatStateCondition_EnemyCountAndProximity MakeCopy(const SLdrCombatStateCondition_EnemyCountAndProximity& from);
};
CHECK_SIZEOF(SLdrCombatStateCondition_EnemyCountAndProximity, 0x20);
