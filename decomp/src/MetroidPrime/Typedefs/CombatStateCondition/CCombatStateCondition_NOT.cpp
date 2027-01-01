#include "MetroidPrime/Typedefs/CombatStateCondition/CCombatStateCondition_NOT.hpp"

CCombatStateCondition_NOT::CCombatStateCondition_NOT(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICombatStateCondition(properties)
, mCondition(ICombatStateCondition::BuildFromScriptData(
      reinterpret_cast< const rstl::rc_ptr< SLdrICombatStateCondition >& >(GetData().mCondition))) {}

CCombatStateCondition_NOT::~CCombatStateCondition_NOT() {}

TYPEDEF_CLASS_SOURCE(CombatStateCondition_NOT, 0xacb8ef4a)
TYPEDEF_CLASS_BUILDS(CombatStateCondition_NOT, CombatStateCondition)

bool CCombatStateCondition_NOT::Passes(const CStateManager& mgr) const {
  return !mCondition.get() || !mCondition->Passes(mgr);
}

const SLdrCombatStateConditionCommonData& CCombatStateCondition_NOT::GetCommonData() const {
  return GetData().mCombatStateConditionCommonData;
}
