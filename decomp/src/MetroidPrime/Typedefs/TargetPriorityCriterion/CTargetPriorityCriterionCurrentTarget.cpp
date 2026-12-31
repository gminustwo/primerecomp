#include "MetroidPrime/Typedefs/TargetPriorityCriterion/CTargetPriorityCriterionCurrentTarget.hpp"

#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/NActorTargeting.hpp"

CTargetPriorityCriterionCurrentTarget::CTargetPriorityCriterionCurrentTarget(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITargetPriorityCriterion(properties) {
  mWeight = GetData().mTargetPriorityCriterionCommonData.mWeight;
}

CTargetPriorityCriterionCurrentTarget::~CTargetPriorityCriterionCurrentTarget() {}

TYPEDEF_CLASS_SOURCE(TargetPriorityCriterionCurrentTarget, 0x2961d003)
TYPEDEF_CLASS_BUILDS(TargetPriorityCriterionCurrentTarget, TargetPriorityCriterion)

void CTargetPriorityCriterionCurrentTarget::AdjustTargetPriority(const CStateManager& mgr,
                                                                 const CCreatureTargetingGOC& targeting,
                                                                 const CEntityGOC& entity,
                                                                 NActorTargeting::SPossibleTarget& target) const {
  if (targeting.GetTargetId() == target.mId) {
    target.mPriority += mWeight;
  }
}
