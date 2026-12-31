#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAIPostScoringCriterionLinkedWanderPoint.hpp"
#include "MetroidPrime/Typedefs/AIPostScoringCriterion/IAIPostScoringCriterion.hpp"

class CCreatureWanderBehaviorGOC;

class CAIPostScoringCriterionLinkedWanderPoint : public IAIPostScoringCriterion {
public:
  CAIPostScoringCriterionLinkedWanderPoint(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CAIPostScoringCriterionLinkedWanderPoint() override;

  TYPEDEF_CLASS(AIPostScoringCriterionLinkedWanderPoint);

  void Configure(CStateManager& mgr, const CEntityGOC& entity) override;
  float CalculateScore(CStateManager& mgr, const IAIPostGOC& post) override;

  const CCreatureWanderBehaviorGOC* GetWanderBehaviorGOC(const CStateManager& mgr) const;

private:
  const SLdrAIPostScoringCriterionLinkedWanderPoint& GetData() const {
    return static_cast< const SLdrAIPostScoringCriterionLinkedWanderPoint& >(*mProperties);
  }

  TUniqueId mComponentId;
  bool mHasComponent;
};
CHECK_SIZEOF(CAIPostScoringCriterionLinkedWanderPoint, 0x20);
