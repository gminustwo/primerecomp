#pragma once

#include "MetroidPrime/ScriptLoader/SLdrTargetSelector_NOT.hpp"
#include "MetroidPrime/Typedefs/TargetSelector/ITargetSelector.hpp"
#include "rstl/auto_ptr.hpp"

class CTargetSelector_NOT : public ITargetSelector {
public:
  CTargetSelector_NOT(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTargetSelector_NOT() override;

  TYPEDEF_CLASS(TargetSelector_NOT);

  void Configure(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity) override;
  bool IsTargetable(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity,
                    const CEntityGOC& target) const override;

private:
  const SLdrTargetSelector_NOT& GetData() const { return static_cast< const SLdrTargetSelector_NOT& >(*mProperties); }

  rstl::auto_ptr< ITargetSelector > mSelector;
};
CHECK_SIZEOF(CTargetSelector_NOT, 0x28);
