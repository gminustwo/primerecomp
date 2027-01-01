#pragma once

#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriterionDamagedBy.hpp"
#include "MetroidPrime/Typedefs/TargetPriorityCriterion/ITargetPriorityCriterion.hpp"

class CTargetPriorityCriterionDamagedBy : public ITargetPriorityCriterion {
public:
  CTargetPriorityCriterionDamagedBy(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTargetPriorityCriterionDamagedBy() override;

  TYPEDEF_CLASS(TargetPriorityCriterionDamagedBy);

  void AdjustTargetPriority(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity,
                            NActorTargeting::SPossibleTarget& target) const override;

private:
  const SLdrTargetPriorityCriterionDamagedBy& GetData() const {
    return static_cast< const SLdrTargetPriorityCriterionDamagedBy& >(*mProperties);
  }
};
CHECK_SIZEOF(CTargetPriorityCriterionDamagedBy, 0x20);
