#pragma once

#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriterionFaction.hpp"
#include "MetroidPrime/Typedefs/TargetPriorityCriterion/ITargetPriorityCriterion.hpp"

class CTargetPriorityCriterionFaction : public ITargetPriorityCriterion {
public:
  CTargetPriorityCriterionFaction(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTargetPriorityCriterionFaction() override;

  TYPEDEF_CLASS(TargetPriorityCriterionFaction);

  void AdjustTargetPriority(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity,
                            NActorTargeting::SPossibleTarget& target) const override;

private:
  const SLdrTargetPriorityCriterionFaction& GetData() const {
    return static_cast< const SLdrTargetPriorityCriterionFaction& >(*mProperties);
  }
};
CHECK_SIZEOF(CTargetPriorityCriterionFaction, 0x20);
