#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCombatStateConditionCommonData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICombatStateCondition.hpp"

class CCombatStateCondition_AND;

struct SLdrCombatStateCondition_AND final : SLdrICombatStateCondition {
  SLdrCombatStateConditionCommonData mCombatStateConditionCommonData;
  TSLdrVector< rstl::rc_ptr< SLdrICombatStateCondition > > mConditions;

  SLdrCombatStateCondition_AND();
  SLdrCombatStateCondition_AND(SLdrCombatStateCondition_AND&& other) = default;
  ~SLdrCombatStateCondition_AND() override;
  SLdrCombatStateCondition_AND& operator=(SLdrCombatStateCondition_AND&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICombatStateCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICombatStateCondition >& self) const override;
  rstl::auto_ptr< CCombatStateCondition_AND > BuildTypedef(const rstl::rc_ptr< SLdrCombatStateCondition_AND >& self) const;

  static void Load(SLdrCombatStateCondition_AND& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCombatStateCondition_AND& from, SLdrCombatStateCondition_AND& to);
  static SLdrCombatStateCondition_AND MakeCopy(const SLdrCombatStateCondition_AND& from);
};
CHECK_SIZEOF(SLdrCombatStateCondition_AND, 0x38);
