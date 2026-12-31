#pragma once

#include "MetroidPrime/ScriptLoader/SLdrTargetSelectorContacted.hpp"
#include "MetroidPrime/Typedefs/TargetSelector/ITargetSelector.hpp"

class CTargetSelectorContacted : public ITargetSelector {
public:
  CTargetSelectorContacted(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTargetSelectorContacted() override;

  TYPEDEF_CLASS(TargetSelectorContacted);

  void Configure(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity) override;
  bool IsTargetable(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity,
                    const CEntityGOC& target) const override;
};
CHECK_SIZEOF(CTargetSelectorContacted, 0x18);
