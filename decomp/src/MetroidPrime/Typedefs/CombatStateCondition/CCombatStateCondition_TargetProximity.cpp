#include "MetroidPrime/Typedefs/CombatStateCondition/CCombatStateCondition_TargetProximity.hpp"

CCombatStateCondition_TargetProximity::CCombatStateCondition_TargetProximity(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICombatStateCondition(properties) {}

CCombatStateCondition_TargetProximity::~CCombatStateCondition_TargetProximity() {}

TYPEDEF_CLASS_SOURCE(CombatStateCondition_TargetProximity, 0xf3f4fbad)
TYPEDEF_CLASS_BUILDS(CombatStateCondition_TargetProximity, CombatStateCondition)

bool CCombatStateCondition_TargetProximity::Passes(const CStateManager& mgr) const { return false; }

const SLdrCombatStateConditionCommonData& CCombatStateCondition_TargetProximity::GetCommonData() const {
  return GetData().mCombatStateConditionCommonData;
}
