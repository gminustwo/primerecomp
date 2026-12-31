#pragma once

#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriterionFactionResponse.hpp"
#include "MetroidPrime/Typedefs/TargetPriorityCriterion/ITargetPriorityCriterion.hpp"

class CTargetPriorityCriterionFactionResponse : public ITargetPriorityCriterion {
public:
  CTargetPriorityCriterionFactionResponse(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTargetPriorityCriterionFactionResponse() override;

  TYPEDEF_CLASS(TargetPriorityCriterionFactionResponse);

  void AdjustTargetPriority(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity,
                            NActorTargeting::SPossibleTarget& target) const override;

private:
  const SLdrTargetPriorityCriterionFactionResponse& GetData() const {
    return static_cast< const SLdrTargetPriorityCriterionFactionResponse& >(*mProperties);
  }
};
CHECK_SIZEOF(CTargetPriorityCriterionFactionResponse, 0x20);
