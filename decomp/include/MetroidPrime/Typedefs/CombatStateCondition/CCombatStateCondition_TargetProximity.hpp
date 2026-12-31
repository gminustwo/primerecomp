#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCombatStateCondition_TargetProximity.hpp"
#include "MetroidPrime/Typedefs/CombatStateCondition/ICombatStateCondition.hpp"

// Not finished: it never passes.
class CCombatStateCondition_TargetProximity : public ICombatStateCondition {
public:
  CCombatStateCondition_TargetProximity(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCombatStateCondition_TargetProximity() override;

  TYPEDEF_CLASS(CombatStateCondition_TargetProximity);

  bool Passes(const CStateManager& mgr) const override;
  const SLdrCombatStateConditionCommonData& GetCommonData() const override;

private:
  const SLdrCombatStateCondition_TargetProximity& GetData() const {
    return static_cast< const SLdrCombatStateCondition_TargetProximity& >(*mProperties);
  }
};
CHECK_SIZEOF(CCombatStateCondition_TargetProximity, 0x18);
