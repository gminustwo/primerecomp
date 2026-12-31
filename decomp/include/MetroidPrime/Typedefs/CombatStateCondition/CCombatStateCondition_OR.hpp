#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCombatStateCondition_OR.hpp"
#include "MetroidPrime/Typedefs/CombatStateCondition/ICombatStateCondition.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/vector.hpp"

// Any of them.
class CCombatStateCondition_OR : public ICombatStateCondition {
public:
  CCombatStateCondition_OR(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCombatStateCondition_OR() override;

  TYPEDEF_CLASS(CombatStateCondition_OR);

  bool Passes(const CStateManager& mgr) const override;
  const SLdrCombatStateConditionCommonData& GetCommonData() const override;

private:
  const SLdrCombatStateCondition_OR& GetData() const {
    return static_cast< const SLdrCombatStateCondition_OR& >(*mProperties);
  }

  rstl::vector< rstl::auto_ptr< ICombatStateCondition > > mConditions;
};
CHECK_SIZEOF(CCombatStateCondition_OR, 0x28);
