#pragma once

#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriterionUnobstructedPath.hpp"
#include "MetroidPrime/Typedefs/TargetPriorityCriterion/ITargetPriorityCriterion.hpp"

class CTargetPriorityCriterionUnobstructedPath : public ITargetPriorityCriterion {
public:
  CTargetPriorityCriterionUnobstructedPath(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTargetPriorityCriterionUnobstructedPath() override;

  TYPEDEF_CLASS(TargetPriorityCriterionUnobstructedPath);

  void AdjustTargetPriority(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity,
                            NActorTargeting::SPossibleTarget& target) const override;

private:
  const SLdrTargetPriorityCriterionUnobstructedPath& GetData() const {
    return static_cast< const SLdrTargetPriorityCriterionUnobstructedPath& >(*mProperties);
  }
};
CHECK_SIZEOF(CTargetPriorityCriterionUnobstructedPath, 0x20);
