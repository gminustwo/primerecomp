#include "MetroidPrime/Typedefs/TargetPriorityCriterion/CTargetPriorityCriterionDamagedBy.hpp"

#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/NActorTargeting.hpp"

CTargetPriorityCriterionDamagedBy::CTargetPriorityCriterionDamagedBy(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITargetPriorityCriterion(properties) {
  mWeight = GetData().mTargetPriorityCriterionCommonData.mWeight;
}

CTargetPriorityCriterionDamagedBy::~CTargetPriorityCriterionDamagedBy() {}

TYPEDEF_CLASS_SOURCE(TargetPriorityCriterionDamagedBy, 0x87260a27)
TYPEDEF_CLASS_BUILDS(TargetPriorityCriterionDamagedBy, TargetPriorityCriterion)

void CTargetPriorityCriterionDamagedBy::AdjustTargetPriority(const CStateManager& mgr,
                                                             const CCreatureTargetingGOC& targeting,
                                                             const CEntityGOC& entity,
                                                             NActorTargeting::SPossibleTarget& target) const {
  if (targeting.GetLastAttackerId() == target.mId && targeting.GetTimeSinceDamaged() <= GetData().mMaxTime) {
    target.mPriority += mWeight;
  }
}
