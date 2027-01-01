#include "MetroidPrime/Typedefs/TargetPriorityCriterion/CTargetPriorityCriterionScriptedOverride.hpp"

#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/NActorTargeting.hpp"

CTargetPriorityCriterionScriptedOverride::CTargetPriorityCriterionScriptedOverride(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITargetPriorityCriterion(properties) {
  mWeight = 1.f;
}

CTargetPriorityCriterionScriptedOverride::~CTargetPriorityCriterionScriptedOverride() {}

TYPEDEF_CLASS_SOURCE(TargetPriorityCriterionScriptedOverride, 0x9d60e6c6)
TYPEDEF_CLASS_BUILDS(TargetPriorityCriterionScriptedOverride, TargetPriorityCriterion)

void CTargetPriorityCriterionScriptedOverride::AdjustTargetPriority(const CStateManager& mgr,
                                                                    const CCreatureTargetingGOC& targeting,
                                                                    const CEntityGOC& entity,
                                                                    NActorTargeting::SPossibleTarget& target) const {
  switch (targeting.GetScriptedOverridePriority(target.mId)) {
  case 1:
    target.mPriority += mWeight * GetData().mPriority1.mWeight;
    break;
  case 2:
    target.mPriority += mWeight * GetData().mPriority2.mWeight;
    break;
  }
}
