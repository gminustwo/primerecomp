#include "MetroidPrime/Typedefs/TargetPriorityCriterion/CTargetPriorityCriteraIsTargetingMe.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NActorTargeting.hpp"

CTargetPriorityCriteraIsTargetingMe::CTargetPriorityCriteraIsTargetingMe(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITargetPriorityCriterion(properties) {
  mWeight = GetData().mTargetPriorityCriterionCommonData.mWeight;
}

CTargetPriorityCriteraIsTargetingMe::~CTargetPriorityCriteraIsTargetingMe() {}

TYPEDEF_CLASS_SOURCE(TargetPriorityCriteraIsTargetingMe, 0x2207ae6b)
TYPEDEF_CLASS_BUILDS(TargetPriorityCriteraIsTargetingMe, TargetPriorityCriterion)

void CTargetPriorityCriteraIsTargetingMe::AdjustTargetPriority(const CStateManager& mgr,
                                                               const CCreatureTargetingGOC& targeting,
                                                               const CEntityGOC& entity,
                                                               NActorTargeting::SPossibleTarget& target) const {
  const CGameObjectComponent* component = mgr.GetObjectManager().GetComponentById(target.mId);
  const CEntityGOC* candidate = component != nullptr ? component->EntityGOC() : nullptr;
  if (candidate == nullptr) {
    return;
  }
  if (NActorTargeting::GetTargetOfEntity(mgr, *candidate) == entity.GetUniqueId()) {
    target.mPriority += mWeight;
  }
}
