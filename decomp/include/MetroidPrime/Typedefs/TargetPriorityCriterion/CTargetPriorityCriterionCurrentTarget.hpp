#pragma once

#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriterionCurrentTarget.hpp"
#include "MetroidPrime/Typedefs/TargetPriorityCriterion/ITargetPriorityCriterion.hpp"

class CTargetPriorityCriterionCurrentTarget : public ITargetPriorityCriterion {
public:
  CTargetPriorityCriterionCurrentTarget(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTargetPriorityCriterionCurrentTarget() override;

  TYPEDEF_CLASS(TargetPriorityCriterionCurrentTarget);

  void AdjustTargetPriority(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity,
                            NActorTargeting::SPossibleTarget& target) const override;

private:
  const SLdrTargetPriorityCriterionCurrentTarget& GetData() const {
    return static_cast< const SLdrTargetPriorityCriterionCurrentTarget& >(*mProperties);
  }
};
CHECK_SIZEOF(CTargetPriorityCriterionCurrentTarget, 0x20);
