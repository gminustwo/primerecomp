#include "MetroidPrime/Typedefs/CreatureCondition/CCreatureConditionRecentlyDamaged.hpp"

#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/IConditionEvaluator.hpp"

CCreatureConditionRecentlyDamaged::CCreatureConditionRecentlyDamaged(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureCondition(properties) {}

CCreatureConditionRecentlyDamaged::~CCreatureConditionRecentlyDamaged() {}

TYPEDEF_CLASS_SOURCE(CreatureConditionRecentlyDamaged, 0x68c63618)
TYPEDEF_CLASS_BUILDS(CreatureConditionRecentlyDamaged, CreatureCondition)

void CCreatureConditionRecentlyDamaged::Initialize(CStateManager& mgr, CEntityGOC& entity) {}

bool CCreatureConditionRecentlyDamaged::Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                               const CUseConditionTarget* target) const {
  const CCreatureTargetingGOC* targeting =
      FindComponent< CCreatureTargetingGOC >(mgr, evaluator.GetEntityGOC(), 0x2095a979);
  return targeting && targeting->GetTimeSinceDamaged() <= GetData().mMaxTime;
}
