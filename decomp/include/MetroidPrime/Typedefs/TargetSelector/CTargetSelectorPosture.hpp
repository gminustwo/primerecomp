#pragma once

#include "MetroidPrime/ScriptLoader/SLdrTargetSelectorPosture.hpp"
#include "MetroidPrime/Typedefs/TargetSelector/ITargetSelector.hpp"

class CTargetSelectorPosture : public ITargetSelector {
public:
  CTargetSelectorPosture(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTargetSelectorPosture() override;

  TYPEDEF_CLASS(TargetSelectorPosture);

  void Configure(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity) override;
  bool IsTargetable(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity,
                    const CEntityGOC& target) const override;

private:
  const SLdrTargetSelectorPosture& GetData() const {
    return static_cast< const SLdrTargetSelectorPosture& >(*mProperties);
  }
};
CHECK_SIZEOF(CTargetSelectorPosture, 0x18);
