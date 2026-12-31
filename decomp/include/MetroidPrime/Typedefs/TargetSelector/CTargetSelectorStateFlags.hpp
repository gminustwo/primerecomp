#pragma once

#include "MetroidPrime/ScriptLoader/SLdrTargetSelectorStateFlags.hpp"
#include "MetroidPrime/Typedefs/TargetSelector/ITargetSelector.hpp"

class CTargetSelectorStateFlags : public ITargetSelector {
public:
  CTargetSelectorStateFlags(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTargetSelectorStateFlags() override;

  TYPEDEF_CLASS(TargetSelectorStateFlags);

  void Configure(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity) override;
  bool IsTargetable(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity,
                    const CEntityGOC& target) const override;
};
CHECK_SIZEOF(CTargetSelectorStateFlags, 0x18);
