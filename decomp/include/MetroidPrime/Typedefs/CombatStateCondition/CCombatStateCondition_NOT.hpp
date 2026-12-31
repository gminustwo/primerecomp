#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCombatStateCondition_NOT.hpp"
#include "MetroidPrime/Typedefs/CombatStateCondition/ICombatStateCondition.hpp"
#include "rstl/auto_ptr.hpp"

class CCombatStateCondition_NOT : public ICombatStateCondition {
public:
  CCombatStateCondition_NOT(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCombatStateCondition_NOT() override;

  TYPEDEF_CLASS(CombatStateCondition_NOT);

  bool Passes(const CStateManager& mgr) const override;
  const SLdrCombatStateConditionCommonData& GetCommonData() const override;

private:
  const SLdrCombatStateCondition_NOT& GetData() const {
    return static_cast< const SLdrCombatStateCondition_NOT& >(*mProperties);
  }

  rstl::auto_ptr< ICombatStateCondition > mCondition;
};
CHECK_SIZEOF(CCombatStateCondition_NOT, 0x28);
