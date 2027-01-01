#pragma once

#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriterionTeamSize.hpp"
#include "MetroidPrime/Typedefs/TargetPriorityCriterion/ITargetPriorityCriterion.hpp"

class CTargetPriorityCriterionTeamSize : public ITargetPriorityCriterion {
public:
  CTargetPriorityCriterionTeamSize(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTargetPriorityCriterionTeamSize() override;

  TYPEDEF_CLASS(TargetPriorityCriterionTeamSize);

  void AdjustTargetPriority(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity,
                            NActorTargeting::SPossibleTarget& target) const override;

  const SLdrTeamSizeTargetPriorityModifiers& GetPriorityModifierScriptDataForTarget(const CStateManager& mgr,
                                                                                    const TUniqueId& target) const;
  int CalculateTargeterCountForTarget(const CStateManager& mgr, const CEntityGOC& target) const;

private:
  const SLdrTargetPriorityCriterionTeamSize& GetData() const {
    return static_cast< const SLdrTargetPriorityCriterionTeamSize& >(*mProperties);
  }
};
CHECK_SIZEOF(CTargetPriorityCriterionTeamSize, 0x20);
