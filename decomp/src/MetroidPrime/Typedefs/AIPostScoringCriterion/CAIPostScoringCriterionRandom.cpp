#include "MetroidPrime/Typedefs/AIPostScoringCriterion/CAIPostScoringCriterionRandom.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/IAIPostGOC.hpp"

CAIPostScoringCriterionRandom::CAIPostScoringCriterionRandom(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IAIPostScoringCriterion(properties), mEntity(nullptr), mConfigured(false) {}

CAIPostScoringCriterionRandom::~CAIPostScoringCriterionRandom() {}

TYPEDEF_CLASS_SOURCE(AIPostScoringCriterionRandom, 0x9380ed3b)
TYPEDEF_CLASS_BUILDS(AIPostScoringCriterionRandom, AIPostScoringCriterion)

void CAIPostScoringCriterionRandom::Configure(CStateManager& mgr, const CEntityGOC& entity) {
  mEntity = &entity;
  mConfigured = true;
}

float CAIPostScoringCriterionRandom::CalculateScore(CStateManager& mgr, const IAIPostGOC& post) {
  if (!mConfigured || !GetData().mEnabled) {
    return 0.f;
  }
  return mEntity->GetArea()->Random().Float() * GetData().mMaxScore;
}
