#pragma once

#include "MetroidPrime/ScriptLoader/SLdrTargetSelector_OR.hpp"
#include "MetroidPrime/Typedefs/TargetSelector/ITargetSelector.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/vector.hpp"

// Any of them.
class CTargetSelector_OR : public ITargetSelector {
public:
  CTargetSelector_OR(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTargetSelector_OR() override;

  TYPEDEF_CLASS(TargetSelector_OR);

  void Configure(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity) override;
  bool IsTargetable(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity,
                    const CEntityGOC& target) const override;

private:
  const SLdrTargetSelector_OR& GetData() const { return static_cast< const SLdrTargetSelector_OR& >(*mProperties); }

  rstl::vector< rstl::auto_ptr< ITargetSelector > > mSelectors;
};
CHECK_SIZEOF(CTargetSelector_OR, 0x28);
