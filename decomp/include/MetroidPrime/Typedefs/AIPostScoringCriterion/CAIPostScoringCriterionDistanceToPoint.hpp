#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAIPostScoringCriterionDistanceToPoint.hpp"
#include "MetroidPrime/Typedefs/AIPostScoringCriterion/IAIPostScoringCriterion.hpp"

class CAIPostScoringCriterionDistanceToPoint : public IAIPostScoringCriterion {
public:
  CAIPostScoringCriterionDistanceToPoint(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CAIPostScoringCriterionDistanceToPoint() override;

  TYPEDEF_CLASS(AIPostScoringCriterionDistanceToPoint);

  void Configure(CStateManager& mgr, const CEntityGOC& entity) override;
  float CalculateScore(CStateManager& mgr, const IAIPostGOC& post) override;

private:
  const SLdrAIPostScoringCriterionDistanceToPoint& GetData() const {
    return static_cast< const SLdrAIPostScoringCriterionDistanceToPoint& >(*mProperties);
  }

  TUniqueId mEntityId;
};
CHECK_SIZEOF(CAIPostScoringCriterionDistanceToPoint, 0x20);
