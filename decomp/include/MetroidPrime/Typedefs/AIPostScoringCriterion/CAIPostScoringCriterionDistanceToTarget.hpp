#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAIPostScoringCriterionDistanceToTarget.hpp"
#include "MetroidPrime/Typedefs/AIPostScoringCriterion/IAIPostScoringCriterion.hpp"

class CCreatureTargetingGOC;

class CAIPostScoringCriterionDistanceToTarget : public IAIPostScoringCriterion {
public:
  CAIPostScoringCriterionDistanceToTarget(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CAIPostScoringCriterionDistanceToTarget() override;

  TYPEDEF_CLASS(AIPostScoringCriterionDistanceToTarget);

  void Configure(CStateManager& mgr, const CEntityGOC& entity) override;
  float CalculateScore(CStateManager& mgr, const IAIPostGOC& post) override;

  bool PassesTest(CStateManager& mgr, const IAIPostGOC& post) const;
  const CCreatureTargetingGOC* GetTargetingBehaviorGOC(const CStateManager& mgr) const;

private:
  const SLdrAIPostScoringCriterionDistanceToTarget& GetData() const {
    return static_cast< const SLdrAIPostScoringCriterionDistanceToTarget& >(*mProperties);
  }

  TUniqueId mComponentId;
  bool mHasComponent;
};
CHECK_SIZEOF(CAIPostScoringCriterionDistanceToTarget, 0x20);
