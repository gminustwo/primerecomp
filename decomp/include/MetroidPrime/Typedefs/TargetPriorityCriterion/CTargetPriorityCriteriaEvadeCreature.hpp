#pragma once

#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriteriaEvadeCreature.hpp"
#include "MetroidPrime/Typedefs/TargetPriorityCriterion/ITargetPriorityCriterion.hpp"

class CTargetPriorityCriteriaEvadeCreature : public ITargetPriorityCriterion {
public:
  CTargetPriorityCriteriaEvadeCreature(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTargetPriorityCriteriaEvadeCreature() override;

  TYPEDEF_CLASS(TargetPriorityCriteriaEvadeCreature);

  void AdjustTargetPriority(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity,
                            NActorTargeting::SPossibleTarget& target) const override;

private:
  const SLdrTargetPriorityCriteriaEvadeCreature& GetData() const {
    return static_cast< const SLdrTargetPriorityCriteriaEvadeCreature& >(*mProperties);
  }
};
CHECK_SIZEOF(CTargetPriorityCriteriaEvadeCreature, 0x20);
