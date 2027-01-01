#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCombatStateCondition_EnemyCountAndProximity.hpp"
#include "MetroidPrime/Typedefs/CombatStateCondition/ICombatStateCondition.hpp"

// How many enemies are after the player, or how many of them are near.
class CCombatStateCondition_EnemyCountAndProximity : public ICombatStateCondition {
public:
  CCombatStateCondition_EnemyCountAndProximity(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCombatStateCondition_EnemyCountAndProximity() override;

  TYPEDEF_CLASS(CombatStateCondition_EnemyCountAndProximity);

  bool Passes(const CStateManager& mgr) const override;
  const SLdrCombatStateConditionCommonData& GetCommonData() const override;

private:
  const SLdrCombatStateCondition_EnemyCountAndProximity& GetData() const {
    return static_cast< const SLdrCombatStateCondition_EnemyCountAndProximity& >(*mProperties);
  }
};
CHECK_SIZEOF(CCombatStateCondition_EnemyCountAndProximity, 0x18);
