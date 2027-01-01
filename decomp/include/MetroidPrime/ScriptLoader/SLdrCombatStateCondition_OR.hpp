#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCombatStateConditionCommonData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICombatStateCondition.hpp"

class CCombatStateCondition_OR;

struct SLdrCombatStateCondition_OR final : SLdrICombatStateCondition {
  SLdrCombatStateConditionCommonData mCombatStateConditionCommonData;
  TSLdrVector< rstl::rc_ptr< SLdrICombatStateCondition > > mConditions;

  SLdrCombatStateCondition_OR();
  SLdrCombatStateCondition_OR(SLdrCombatStateCondition_OR&& other) = default;
  ~SLdrCombatStateCondition_OR() override;
  SLdrCombatStateCondition_OR& operator=(SLdrCombatStateCondition_OR&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICombatStateCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICombatStateCondition >& self) const override;
  rstl::auto_ptr< CCombatStateCondition_OR > BuildTypedef(const rstl::rc_ptr< SLdrCombatStateCondition_OR >& self) const;

  static void Load(SLdrCombatStateCondition_OR& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCombatStateCondition_OR& from, SLdrCombatStateCondition_OR& to);
  static SLdrCombatStateCondition_OR MakeCopy(const SLdrCombatStateCondition_OR& from);
};
CHECK_SIZEOF(SLdrCombatStateCondition_OR, 0x38);
