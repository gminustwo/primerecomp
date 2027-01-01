#pragma once

#include "MetroidPrime/ScriptLoader/SLdrTargetSelector_AND.hpp"
#include "MetroidPrime/Typedefs/TargetSelector/ITargetSelector.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/vector.hpp"

// All of them.
class CTargetSelector_AND : public ITargetSelector {
public:
  CTargetSelector_AND(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTargetSelector_AND() override;

  TYPEDEF_CLASS(TargetSelector_AND);

  void Configure(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity) override;
  bool IsTargetable(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity,
                    const CEntityGOC& target) const override;

private:
  const SLdrTargetSelector_AND& GetData() const { return static_cast< const SLdrTargetSelector_AND& >(*mProperties); }

  rstl::vector< rstl::auto_ptr< ITargetSelector > > mSelectors;
};
CHECK_SIZEOF(CTargetSelector_AND, 0x28);
