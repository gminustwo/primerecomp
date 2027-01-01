#include "MetroidPrime/Typedefs/AIPostScoringCriterion/CAIPostScoringCriterionClosestToForward.hpp"

#include "Kyoto/Math/CUnitVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/IAIPostGOC.hpp"

CAIPostScoringCriterionClosestToForward::CAIPostScoringCriterionClosestToForward(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IAIPostScoringCriterion(properties), mEntity(nullptr), mConfigured(false) {}

CAIPostScoringCriterionClosestToForward::~CAIPostScoringCriterionClosestToForward() {}

TYPEDEF_CLASS_SOURCE(AIPostScoringCriterionClosestToForward, 0x5985296c)
TYPEDEF_CLASS_BUILDS(AIPostScoringCriterionClosestToForward, AIPostScoringCriterion)

void CAIPostScoringCriterionClosestToForward::Configure(CStateManager& mgr, const CEntityGOC& entity) {
  mEntity = &entity;
  mConfigured = true;
}

float CAIPostScoringCriterionClosestToForward::CalculateScore(CStateManager& mgr, const IAIPostGOC& post) {
  if (!mConfigured || !GetData().mEnabled) {
    return 0.f;
  }
  const CEntityGOC::SPlacement& placement = mEntity->Placement();
  const CUnitVector3f direction(post.EntityGOC()->Placement().mTranslation - placement.mTranslation);
  return GetData().mScore * ((CVector3f::Dot(placement.mTransform.GetColumn(2), direction) + 1.f) * 0.5f);
}
