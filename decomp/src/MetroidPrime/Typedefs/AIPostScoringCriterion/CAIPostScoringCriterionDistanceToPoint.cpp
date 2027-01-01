#include "MetroidPrime/Typedefs/AIPostScoringCriterion/CAIPostScoringCriterionDistanceToPoint.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/IAIPostGOC.hpp"

CAIPostScoringCriterionDistanceToPoint::CAIPostScoringCriterionDistanceToPoint(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IAIPostScoringCriterion(properties), mEntityId(kInvalidUniqueId) {}

CAIPostScoringCriterionDistanceToPoint::~CAIPostScoringCriterionDistanceToPoint() {}

TYPEDEF_CLASS_SOURCE(AIPostScoringCriterionDistanceToPoint, 0x8397dc23)
TYPEDEF_CLASS_BUILDS(AIPostScoringCriterionDistanceToPoint, AIPostScoringCriterion)

void CAIPostScoringCriterionDistanceToPoint::Configure(CStateManager& mgr, const CEntityGOC& entity) {
  mEntityId = entity.GetUniqueId();
}

float CAIPostScoringCriterionDistanceToPoint::CalculateScore(CStateManager& mgr, const IAIPostGOC& post) {
  const CGameObjectComponent* component = mgr.ObjectManager().GetComponentById(mEntityId);
  if (!component || !component->EntityGOC()) {
    return 0.f;
  }
  const CVector3f offset =
      post.EntityGOC()->Placement().mTranslation - component->EntityGOC()->Placement().mTranslation;
  const float distance = offset.Magnitude();
  const float most = GetData().mMaxScore;
  return CMath::Clamp(0.f, most * (1.f - distance / GetData().mMaxDistance), most);
}
