#include "MetroidPrime/Typedefs/CreatureCondition/CCreatureConditionLineOfSight.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/IConditionEvaluator.hpp"

CCreatureConditionLineOfSight::CCreatureConditionLineOfSight(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureCondition(properties) {}

CCreatureConditionLineOfSight::~CCreatureConditionLineOfSight() {}

TYPEDEF_CLASS_SOURCE(CreatureConditionLineOfSight, 0x0f1b44da)
TYPEDEF_CLASS_BUILDS(CreatureConditionLineOfSight, CreatureCondition)

void CCreatureConditionLineOfSight::Initialize(CStateManager& mgr, CEntityGOC& entity) {}

bool CCreatureConditionLineOfSight::Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                           const CUseConditionTarget* target) const {
  return target && evaluator.GetTimeWithLineOfSight(mgr, target->GetEntityGOC()->GetUniqueId()) >= GetData().mMinTime;
}
