#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCombatStateConditionCommonData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICombatStateCondition.hpp"

class CCombatStateCondition_NOT;

struct SLdrCombatStateCondition_NOT final : SLdrICombatStateCondition {
  SLdrCombatStateConditionCommonData mCombatStateConditionCommonData;
  rstl::rc_ptr< STypedefInterfaceProperties > mCondition;

  SLdrCombatStateCondition_NOT();
  SLdrCombatStateCondition_NOT(SLdrCombatStateCondition_NOT&& other) = default;
  ~SLdrCombatStateCondition_NOT() override;
  SLdrCombatStateCondition_NOT& operator=(SLdrCombatStateCondition_NOT&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICombatStateCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICombatStateCondition >& self) const override;
  rstl::auto_ptr< CCombatStateCondition_NOT > BuildTypedef(const rstl::rc_ptr< SLdrCombatStateCondition_NOT >& self) const;

  static void Load(SLdrCombatStateCondition_NOT& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCombatStateCondition_NOT& from, SLdrCombatStateCondition_NOT& to);
  static SLdrCombatStateCondition_NOT MakeCopy(const SLdrCombatStateCondition_NOT& from);
};
CHECK_SIZEOF(SLdrCombatStateCondition_NOT, 0x20);
