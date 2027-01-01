#include "MetroidPrime/Typedefs/CreatureCondition/CCreatureConditionRecentlyDamagedTarget.hpp"

#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/IConditionEvaluator.hpp"

CCreatureConditionRecentlyDamagedTarget::CCreatureConditionRecentlyDamagedTarget(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureCondition(properties) {}

CCreatureConditionRecentlyDamagedTarget::~CCreatureConditionRecentlyDamagedTarget() {}

TYPEDEF_CLASS_SOURCE(CreatureConditionRecentlyDamagedTarget, 0x9fc1f1b0)
TYPEDEF_CLASS_BUILDS(CreatureConditionRecentlyDamagedTarget, CreatureCondition)

void CCreatureConditionRecentlyDamagedTarget::Initialize(CStateManager& mgr, CEntityGOC& entity) {}

bool CCreatureConditionRecentlyDamagedTarget::Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                                     const CUseConditionTarget* target) const {
  return (GetData().mCurrentTargetOnly ? evaluator.GetTimeSinceDamagedCurrentTarget(mgr)
                                       : evaluator.GetTimeSinceAnyDamageApplied(mgr)) <= GetData().mMaxTime;
}
