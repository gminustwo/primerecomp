#include "MetroidPrime/Typedefs/CombatStateCondition/CCombatStateCondition_OR.hpp"

CCombatStateCondition_OR::CCombatStateCondition_OR(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICombatStateCondition(properties) {
  mConditions.reserve(GetData().mConditions.size());
  for (const rstl::rc_ptr< SLdrICombatStateCondition >& condition : GetData().mConditions) {
    mConditions.push_back(ICombatStateCondition::BuildFromScriptData(condition));
  }
}

CCombatStateCondition_OR::~CCombatStateCondition_OR() {}

TYPEDEF_CLASS_SOURCE(CombatStateCondition_OR, 0xcdeeb8f3)
TYPEDEF_CLASS_BUILDS(CombatStateCondition_OR, CombatStateCondition)

bool CCombatStateCondition_OR::Passes(const CStateManager& mgr) const {
  for (const rstl::auto_ptr< ICombatStateCondition >& condition : mConditions) {
    if (condition.get() && condition->Passes(mgr)) {
      return true;
    }
  }
  return false;
}

const SLdrCombatStateConditionCommonData& CCombatStateCondition_OR::GetCommonData() const {
  return GetData().mCombatStateConditionCommonData;
}
