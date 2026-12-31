#pragma once

#include "MetroidPrime/ScriptLoader/SLdrTargetPriorityCriteraIsTargetingMe.hpp"
#include "MetroidPrime/Typedefs/TargetPriorityCriterion/ITargetPriorityCriterion.hpp"

class CTargetPriorityCriteraIsTargetingMe : public ITargetPriorityCriterion {
public:
  CTargetPriorityCriteraIsTargetingMe(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTargetPriorityCriteraIsTargetingMe() override;

  TYPEDEF_CLASS(TargetPriorityCriteraIsTargetingMe);

  void AdjustTargetPriority(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity,
                            NActorTargeting::SPossibleTarget& target) const override;

private:
  const SLdrTargetPriorityCriteraIsTargetingMe& GetData() const {
    return static_cast< const SLdrTargetPriorityCriteraIsTargetingMe& >(*mProperties);
  }
};
CHECK_SIZEOF(CTargetPriorityCriteraIsTargetingMe, 0x20);
