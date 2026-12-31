#pragma once

#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriterionDistance.hpp"
#include "MetroidPrime/Typedefs/TargetPriorityCriterion/ITargetPriorityCriterion.hpp"

class CTargetPriorityCriterionDistance : public ITargetPriorityCriterion {
public:
  CTargetPriorityCriterionDistance(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTargetPriorityCriterionDistance() override;

  TYPEDEF_CLASS(TargetPriorityCriterionDistance);

  void AdjustTargetPriority(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity,
                            NActorTargeting::SPossibleTarget& target) const override;

private:
  const SLdrTargetPriorityCriterionDistance& GetData() const {
    return static_cast< const SLdrTargetPriorityCriterionDistance& >(*mProperties);
  }
};
CHECK_SIZEOF(CTargetPriorityCriterionDistance, 0x20);
