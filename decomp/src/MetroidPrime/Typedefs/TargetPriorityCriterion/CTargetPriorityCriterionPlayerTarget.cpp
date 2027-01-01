#include "MetroidPrime/Typedefs/TargetPriorityCriterion/CTargetPriorityCriterionPlayerTarget.hpp"

#include "MetroidPrime/NActorTargeting.hpp"

CTargetPriorityCriterionPlayerTarget::CTargetPriorityCriterionPlayerTarget(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITargetPriorityCriterion(properties) {
  mWeight = GetData().mTargetPriorityCriterionCommonData.mWeight;
}

CTargetPriorityCriterionPlayerTarget::~CTargetPriorityCriterionPlayerTarget() {}

TYPEDEF_CLASS_SOURCE(TargetPriorityCriterionPlayerTarget, 0xdbb3181f)
TYPEDEF_CLASS_BUILDS(TargetPriorityCriterionPlayerTarget, TargetPriorityCriterion)

void CTargetPriorityCriterionPlayerTarget::AdjustTargetPriority(const CStateManager& mgr,
                                                                const CCreatureTargetingGOC& targeting,
                                                                const CEntityGOC& entity,
                                                                NActorTargeting::SPossibleTarget& target) const {}
