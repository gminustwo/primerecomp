#pragma once

#include "MetroidPrime/ScriptLoader/SLdrTargetSelectorInRange.hpp"
#include "MetroidPrime/Typedefs/TargetSelector/ITargetSelector.hpp"

class CTargetSelectorInRange : public ITargetSelector {
public:
  CTargetSelectorInRange(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTargetSelectorInRange() override;

  TYPEDEF_CLASS(TargetSelectorInRange);

  void Configure(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity) override;
  bool IsTargetable(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity,
                    const CEntityGOC& target) const override;

  void CacheDistancesSquared();

private:
  const SLdrTargetSelectorInRange& GetData() const {
    return static_cast< const SLdrTargetSelectorInRange& >(*mProperties);
  }

  float mDistanceSquared;
  float mKeepDistanceSquared; // of the one that is the target already
};
CHECK_SIZEOF(CTargetSelectorInRange, 0x20);
