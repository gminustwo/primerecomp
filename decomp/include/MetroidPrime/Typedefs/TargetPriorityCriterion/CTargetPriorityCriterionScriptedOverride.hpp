#pragma once

#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriterionScriptedOverride.hpp"
#include "MetroidPrime/Typedefs/TargetPriorityCriterion/ITargetPriorityCriterion.hpp"

class CTargetPriorityCriterionScriptedOverride : public ITargetPriorityCriterion {
public:
  CTargetPriorityCriterionScriptedOverride(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTargetPriorityCriterionScriptedOverride() override;

  TYPEDEF_CLASS(TargetPriorityCriterionScriptedOverride);

  void AdjustTargetPriority(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity,
                            NActorTargeting::SPossibleTarget& target) const override;

private:
  const SLdrTargetPriorityCriterionScriptedOverride& GetData() const {
    return static_cast< const SLdrTargetPriorityCriterionScriptedOverride& >(*mProperties);
  }
};
CHECK_SIZEOF(CTargetPriorityCriterionScriptedOverride, 0x20);
