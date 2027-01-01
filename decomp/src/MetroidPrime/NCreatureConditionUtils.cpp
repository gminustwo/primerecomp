#include "MetroidPrime/NCreatureConditionUtils.hpp"

#include "MetroidPrime/CCreatureAccess.hpp"
#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/NActorTargeting.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"

namespace NCreatureConditionUtils {

bool CheckCreatureCondition(const CStateManager& mgr, const ICreatureCondition& condition, const CEntityGOC& entity,
                            rstl::optional_object< CTransform4f > transform,
                            rstl::optional_object< CTransform4f > targetTransform) {
  return CheckCreatureCondition(mgr, condition, entity, NActorTargeting::GetTargetEntityGoc(mgr, entity), transform,
                                targetTransform);
}

bool CheckCreatureCondition(const CStateManager& mgr, const ICreatureCondition& condition, const CEntityGOC& entity,
                            const CEntityGOC* target, rstl::optional_object< CTransform4f > transform,
                            rstl::optional_object< CTransform4f > targetTransform) {
  const CCreatureAccess access(entity, transform);
  if (target) {
    const CUseConditionTarget conditionTarget(*target, targetTransform);
    return condition.Passes(mgr, access, &conditionTarget);
  }
  return condition.Passes(mgr, access, nullptr);
}

void InitializeConditionList(CStateManager& mgr, CEntityGOC& entity,
                             rstl::vector< rstl::auto_ptr< ICreatureCondition > >& conditions) {
  for (int i = 0; i < conditions.size(); ++i) {
    if (conditions[i].get()) {
      conditions[i]->Initialize(mgr, entity);
    }
  }
}

} // namespace NCreatureConditionUtils
