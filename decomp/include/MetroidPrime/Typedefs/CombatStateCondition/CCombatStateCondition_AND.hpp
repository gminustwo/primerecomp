#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCombatStateCondition_AND.hpp"
#include "MetroidPrime/Typedefs/CombatStateCondition/ICombatStateCondition.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/vector.hpp"

// All of them.
class CCombatStateCondition_AND : public ICombatStateCondition {
public:
  CCombatStateCondition_AND(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCombatStateCondition_AND() override;

  TYPEDEF_CLASS(CombatStateCondition_AND);

  bool Passes(const CStateManager& mgr) const override;
  const SLdrCombatStateConditionCommonData& GetCommonData() const override;

private:
  const SLdrCombatStateCondition_AND& GetData() const {
    return static_cast< const SLdrCombatStateCondition_AND& >(*mProperties);
  }

  rstl::vector< rstl::auto_ptr< ICombatStateCondition > > mConditions;
};
CHECK_SIZEOF(CCombatStateCondition_AND, 0x28);
