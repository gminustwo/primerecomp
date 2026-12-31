#include "MetroidPrime/Typedefs/CreatureCondition/CCreatureConditionActionControlPoint.hpp"

#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/IConditionEvaluator.hpp"

CCreatureConditionActionControlPoint::CCreatureConditionActionControlPoint(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureCondition(properties) {}

CCreatureConditionActionControlPoint::~CCreatureConditionActionControlPoint() {}

TYPEDEF_CLASS_SOURCE(CreatureConditionActionControlPoint, 0x306e21dc)
TYPEDEF_CLASS_BUILDS(CreatureConditionActionControlPoint, CreatureCondition)

void CCreatureConditionActionControlPoint::Initialize(CStateManager& mgr, CEntityGOC& entity) {}

bool CCreatureConditionActionControlPoint::Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                                  const CUseConditionTarget* target) const {
  return GetData().mActionTag == evaluator.GetActionTag(mgr);
}
