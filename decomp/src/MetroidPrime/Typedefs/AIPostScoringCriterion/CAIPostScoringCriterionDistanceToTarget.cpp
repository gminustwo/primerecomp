#include "MetroidPrime/Typedefs/AIPostScoringCriterion/CAIPostScoringCriterionDistanceToTarget.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/Components/IAIPostGOC.hpp"

CAIPostScoringCriterionDistanceToTarget::CAIPostScoringCriterionDistanceToTarget(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IAIPostScoringCriterion(properties), mComponentId(kInvalidUniqueId), mHasComponent(false) {}

CAIPostScoringCriterionDistanceToTarget::~CAIPostScoringCriterionDistanceToTarget() {}

TYPEDEF_CLASS_SOURCE(AIPostScoringCriterionDistanceToTarget, 0x5c4acc16)
TYPEDEF_CLASS_BUILDS(AIPostScoringCriterionDistanceToTarget, AIPostScoringCriterion)

void CAIPostScoringCriterionDistanceToTarget::Configure(CStateManager& mgr, const CEntityGOC& entity) {
  mComponentId = entity.GetFirstComponentByComponentType(EGOComponentType(0x2095a979)); // CCreatureTargetingGOC
  mHasComponent = mComponentId != kInvalidUniqueId;
}

float CAIPostScoringCriterionDistanceToTarget::CalculateScore(CStateManager& mgr, const IAIPostGOC& post) {
  if (!mHasComponent || !GetData().mEnabled || !PassesTest(mgr, post)) {
    return 0.f;
  }
  return GetData().mScore;
}

const CCreatureTargetingGOC*
CAIPostScoringCriterionDistanceToTarget::GetTargetingBehaviorGOC(const CStateManager& mgr) const {
  return CCreatureTargetingGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mComponentId));
}

bool CAIPostScoringCriterionDistanceToTarget::PassesTest(CStateManager& mgr, const IAIPostGOC& post) const {
  const CEntityGOC* target = GetTargetingBehaviorGOC(mgr)->GetTargetEntityGOC(mgr);
  if (!target || uint(GetData().mRelationalOperator) > 5) {
    return false;
  }
  const float value = (target->Placement().mTranslation - post.EntityGOC()->Placement().mTranslation).MagSquared();
  const float limit = GetData().mDistance * GetData().mDistance;
  // The same: closer than what a float near one can tell apart.
  const auto isSame = [=] { return __builtin_fabsf(value - limit) < 1.1920929e-07f; };
  switch (GetData().mRelationalOperator) { // names of the values aren't known
  case 0:
    return isSame();
  case 1:
    return !isSame();
  case 2:
    return value > limit && !isSame();
  case 3:
    return value >= limit || isSame();
  case 4:
    return value < limit && !isSame();
  case 5:
    return value <= limit || isSame();
  default:
    return false;
  }
}
