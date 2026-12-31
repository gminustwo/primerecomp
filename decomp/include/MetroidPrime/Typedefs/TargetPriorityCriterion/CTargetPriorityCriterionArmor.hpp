#pragma once

#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriterionArmor.hpp"
#include "MetroidPrime/Typedefs/TargetPriorityCriterion/ITargetPriorityCriterion.hpp"

class CTargetPriorityCriterionArmor : public ITargetPriorityCriterion {
public:
  CTargetPriorityCriterionArmor(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTargetPriorityCriterionArmor() override;

  TYPEDEF_CLASS(TargetPriorityCriterionArmor);

  void AdjustTargetPriority(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity,
                            NActorTargeting::SPossibleTarget& target) const override;

private:
  const SLdrTargetPriorityCriterionArmor& GetData() const {
    return static_cast< const SLdrTargetPriorityCriterionArmor& >(*mProperties);
  }
};
CHECK_SIZEOF(CTargetPriorityCriterionArmor, 0x20);
