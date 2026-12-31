#include "MetroidPrime/Typedefs/CombatStateCondition/CCombatStateCondition_AND.hpp"

CCombatStateCondition_AND::CCombatStateCondition_AND(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICombatStateCondition(properties) {
  mConditions.reserve(GetData().mConditions.size());
  for (const rstl::rc_ptr< SLdrICombatStateCondition >& condition : GetData().mConditions) {
    mConditions.push_back(ICombatStateCondition::BuildFromScriptData(condition));
  }
}

CCombatStateCondition_AND::~CCombatStateCondition_AND() {}

TYPEDEF_CLASS_SOURCE(CombatStateCondition_AND, 0x1e1613f2)
TYPEDEF_CLASS_BUILDS(CombatStateCondition_AND, CombatStateCondition)

bool CCombatStateCondition_AND::Passes(const CStateManager& mgr) const {
  for (const rstl::auto_ptr< ICombatStateCondition >& condition : mConditions) {
    if (condition.get() && !condition->Passes(mgr)) {
      return false;
    }
  }
  return !mConditions.empty();
}

const SLdrCombatStateConditionCommonData& CCombatStateCondition_AND::GetCommonData() const {
  return GetData().mCombatStateConditionCommonData;
}
