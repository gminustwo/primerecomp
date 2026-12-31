#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIAttackManagerScoringCriterion.hpp"

class CAttackManagerTimeSinceLastAction;

struct SLdrAttackManagerTimeSinceLastAction final : SLdrIAttackManagerScoringCriterion {
  SLdrAttackManagerTimeSinceLastAction();
  SLdrAttackManagerTimeSinceLastAction(SLdrAttackManagerTimeSinceLastAction&& other) = default;
  ~SLdrAttackManagerTimeSinceLastAction() override;
  SLdrAttackManagerTimeSinceLastAction& operator=(SLdrAttackManagerTimeSinceLastAction&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IAttackManagerScoringCriterion > BuildTypedefInterface(const rstl::rc_ptr< SLdrIAttackManagerScoringCriterion >& self) const override;
  rstl::auto_ptr< CAttackManagerTimeSinceLastAction > BuildTypedef(const rstl::rc_ptr< SLdrAttackManagerTimeSinceLastAction >& self) const;

  static void Load(SLdrAttackManagerTimeSinceLastAction& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAttackManagerTimeSinceLastAction& from, SLdrAttackManagerTimeSinceLastAction& to);
  static SLdrAttackManagerTimeSinceLastAction MakeCopy(const SLdrAttackManagerTimeSinceLastAction& from);
};
CHECK_SIZEOF(SLdrAttackManagerTimeSinceLastAction, 0x8);
