#pragma once

#include "MetroidPrime/ScriptLoader/SLdrTargetSelectorLinked.hpp"
#include "MetroidPrime/Typedefs/TargetSelector/ITargetSelector.hpp"

class CTargetSelectorLinked : public ITargetSelector {
public:
  CTargetSelectorLinked(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTargetSelectorLinked() override;

  TYPEDEF_CLASS(TargetSelectorLinked);

  void Configure(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity) override;
  bool IsTargetable(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity,
                    const CEntityGOC& target) const override;

private:
  const SLdrTargetSelectorLinked& GetData() const {
    return static_cast< const SLdrTargetSelectorLinked& >(*mProperties);
  }
};
CHECK_SIZEOF(CTargetSelectorLinked, 0x18);
