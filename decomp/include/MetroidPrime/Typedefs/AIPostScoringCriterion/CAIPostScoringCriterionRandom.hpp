#pragma once

#include "MetroidPrime/ScriptLoader/SLdrAIPostScoringCriterionRandom.hpp"
#include "MetroidPrime/Typedefs/AIPostScoringCriterion/IAIPostScoringCriterion.hpp"

class CAIPostScoringCriterionRandom : public IAIPostScoringCriterion {
public:
  CAIPostScoringCriterionRandom(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CAIPostScoringCriterionRandom() override;

  TYPEDEF_CLASS(AIPostScoringCriterionRandom);

  void Configure(CStateManager& mgr, const CEntityGOC& entity) override;
  float CalculateScore(CStateManager& mgr, const IAIPostGOC& post) override;

private:
  const SLdrAIPostScoringCriterionRandom& GetData() const {
    return static_cast< const SLdrAIPostScoringCriterionRandom& >(*mProperties);
  }

  const CEntityGOC* mEntity;
  bool mConfigured;
};
CHECK_SIZEOF(CAIPostScoringCriterionRandom, 0x28);
