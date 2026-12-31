#include "MetroidPrime/Typedefs/CreatureCondition/CCreatureConditionRecentlyAttacked.hpp"

#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/IConditionEvaluator.hpp"

CCreatureConditionRecentlyAttacked::CCreatureConditionRecentlyAttacked(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureCondition(properties) {}

CCreatureConditionRecentlyAttacked::~CCreatureConditionRecentlyAttacked() {}

TYPEDEF_CLASS_SOURCE(CreatureConditionRecentlyAttacked, 0xec382ee2)
TYPEDEF_CLASS_BUILDS(CreatureConditionRecentlyAttacked, CreatureCondition)

void CCreatureConditionRecentlyAttacked::Initialize(CStateManager& mgr, CEntityGOC& entity) {}

bool CCreatureConditionRecentlyAttacked::Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                                const CUseConditionTarget* target) const {
  const CCreatureTargetingGOC* targeting =
      FindComponent< CCreatureTargetingGOC >(mgr, evaluator.GetEntityGOC(), 0x2095a979);
  return targeting && targeting->GetTimeSinceAttacked() <= GetData().mMaxTime;
}
