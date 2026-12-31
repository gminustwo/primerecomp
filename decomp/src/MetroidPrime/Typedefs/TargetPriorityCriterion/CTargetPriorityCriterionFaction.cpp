#include "MetroidPrime/Typedefs/TargetPriorityCriterion/CTargetPriorityCriterionFaction.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NActorTargeting.hpp"
#include "MetroidPrime/NFaction.hpp"

CTargetPriorityCriterionFaction::CTargetPriorityCriterionFaction(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITargetPriorityCriterion(properties) {
  mWeight = GetData().mTargetPriorityCriterionCommonData.mWeight;
}

CTargetPriorityCriterionFaction::~CTargetPriorityCriterionFaction() {}

TYPEDEF_CLASS_SOURCE(TargetPriorityCriterionFaction, 0x0ebfd6f2)
TYPEDEF_CLASS_BUILDS(TargetPriorityCriterionFaction, TargetPriorityCriterion)

void CTargetPriorityCriterionFaction::AdjustTargetPriority(const CStateManager& mgr,
                                                           const CCreatureTargetingGOC& targeting,
                                                           const CEntityGOC& entity,
                                                           NActorTargeting::SPossibleTarget& target) const {
  const CGameObjectComponent* component = mgr.GetObjectManager().GetComponentById(target.mId);
  const CEntityGOC* candidate = component != nullptr ? component->EntityGOC() : nullptr;
  if (candidate == nullptr) {
    return;
  }
  if (NFaction::HasFaction(mgr.GetObjectManager(), *candidate, GetData().mFaction)) {
    target.mPriority += mWeight;
  }
}
