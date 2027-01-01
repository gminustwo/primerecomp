#pragma once

#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriterionPlayerTarget.hpp"
#include "MetroidPrime/Typedefs/TargetPriorityCriterion/ITargetPriorityCriterion.hpp"

class CTargetPriorityCriterionPlayerTarget : public ITargetPriorityCriterion {
public:
  CTargetPriorityCriterionPlayerTarget(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTargetPriorityCriterionPlayerTarget() override;

  TYPEDEF_CLASS(TargetPriorityCriterionPlayerTarget);

  void AdjustTargetPriority(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity,
                            NActorTargeting::SPossibleTarget& target) const override;

private:
  const SLdrTargetPriorityCriterionPlayerTarget& GetData() const {
    return static_cast< const SLdrTargetPriorityCriterionPlayerTarget& >(*mProperties);
  }
};
CHECK_SIZEOF(CTargetPriorityCriterionPlayerTarget, 0x20);
