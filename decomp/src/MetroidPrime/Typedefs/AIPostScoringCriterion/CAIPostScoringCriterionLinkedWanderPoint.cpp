#include "MetroidPrime/Typedefs/AIPostScoringCriterion/CAIPostScoringCriterionLinkedWanderPoint.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCreatureWanderBehaviorGOC.hpp"
#include "MetroidPrime/Components/IAIPostGOC.hpp"
#include "rstl/vector.hpp"

static bool Contains(const rstl::vector< TUniqueId >& ids, TUniqueId wanted) {
  for (const TUniqueId& id : ids) {
    if (id == wanted) {
      return true;
    }
  }
  return false;
}

CAIPostScoringCriterionLinkedWanderPoint::CAIPostScoringCriterionLinkedWanderPoint(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IAIPostScoringCriterion(properties), mComponentId(kInvalidUniqueId), mHasComponent(false) {}

CAIPostScoringCriterionLinkedWanderPoint::~CAIPostScoringCriterionLinkedWanderPoint() {}

TYPEDEF_CLASS_SOURCE(AIPostScoringCriterionLinkedWanderPoint, 0x112c2a70)
TYPEDEF_CLASS_BUILDS(AIPostScoringCriterionLinkedWanderPoint, AIPostScoringCriterion)

void CAIPostScoringCriterionLinkedWanderPoint::Configure(CStateManager& mgr, const CEntityGOC& entity) {
  mComponentId = entity.GetFirstComponentByComponentType(EGOComponentType(0x24eb1a32)); // CCreatureWanderBehaviorGOC
  mHasComponent = mComponentId != kInvalidUniqueId;
}

float CAIPostScoringCriterionLinkedWanderPoint::CalculateScore(CStateManager& mgr, const IAIPostGOC& post) {
  float score = 0.f;
  if (mHasComponent && GetData().mEnabled) {
    const rstl::vector< TUniqueId >& points = GetWanderBehaviorGOC(mgr)->GetLinkedWanderPoints();
    const TUniqueId point =
        post.EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(0xe262f4af)); // CWanderPointGOC
    if (Contains(points, point)) {
      score += GetData().mScore;
    }
  }
  return score;
}

const CCreatureWanderBehaviorGOC*
CAIPostScoringCriterionLinkedWanderPoint::GetWanderBehaviorGOC(const CStateManager& mgr) const {
  return CCreatureWanderBehaviorGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mComponentId));
}
