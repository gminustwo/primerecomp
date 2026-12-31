#pragma once

#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriterionFacingTarget.hpp"
#include "MetroidPrime/Typedefs/TargetPriorityCriterion/ITargetPriorityCriterion.hpp"

class CTargetPriorityCriterionFacingTarget : public ITargetPriorityCriterion {
public:
  CTargetPriorityCriterionFacingTarget(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTargetPriorityCriterionFacingTarget() override;

  TYPEDEF_CLASS(TargetPriorityCriterionFacingTarget);

  void AdjustTargetPriority(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity,
                            NActorTargeting::SPossibleTarget& target) const override;

private:
  const SLdrTargetPriorityCriterionFacingTarget& GetData() const {
    return static_cast< const SLdrTargetPriorityCriterionFacingTarget& >(*mProperties);
  }
};
CHECK_SIZEOF(CTargetPriorityCriterionFacingTarget, 0x20);
