#pragma once

#include "MetroidPrime/ScriptLoader/SLdrAIPostScoringCriterionClosestToForward.hpp"
#include "MetroidPrime/Typedefs/AIPostScoringCriterion/IAIPostScoringCriterion.hpp"

class CAIPostScoringCriterionClosestToForward : public IAIPostScoringCriterion {
public:
  CAIPostScoringCriterionClosestToForward(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CAIPostScoringCriterionClosestToForward() override;

  TYPEDEF_CLASS(AIPostScoringCriterionClosestToForward);

  void Configure(CStateManager& mgr, const CEntityGOC& entity) override;
  float CalculateScore(CStateManager& mgr, const IAIPostGOC& post) override;

private:
  const SLdrAIPostScoringCriterionClosestToForward& GetData() const {
    return static_cast< const SLdrAIPostScoringCriterionClosestToForward& >(*mProperties);
  }

  const CEntityGOC* mEntity;
  bool mConfigured;
};
CHECK_SIZEOF(CAIPostScoringCriterionClosestToForward, 0x28);
