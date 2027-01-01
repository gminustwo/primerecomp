#pragma once

#include "MetroidPrime/ScriptLoader/SLdrAttackManagerTimeSinceLastAction.hpp"
#include "MetroidPrime/Typedefs/AttackManagerScoringCriterion/IAttackManagerScoringCriterion.hpp"

class CAttackManagerTimeSinceLastAction : public IAttackManagerScoringCriterion {
public:
  CAttackManagerTimeSinceLastAction(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CAttackManagerTimeSinceLastAction() override;

  TYPEDEF_CLASS(AttackManagerTimeSinceLastAction);

  float CalculateScore(CStateManager& mgr, const NCreatureAction::SActionTokenRequest& request) override;
};
CHECK_SIZEOF(CAttackManagerTimeSinceLastAction, 0x18);
