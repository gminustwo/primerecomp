#pragma once

#include "Collision/ICollisionFilter.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTargetSelectorOverCollision.hpp"
#include "MetroidPrime/Typedefs/TargetSelector/ITargetSelector.hpp"
#include "rstl/rc_ptr.hpp"

class CTargetSelectorOverCollision : public ITargetSelector {
public:
  CTargetSelectorOverCollision(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTargetSelectorOverCollision() override;

  TYPEDEF_CLASS(TargetSelectorOverCollision);

  void Configure(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity) override;
  bool IsTargetable(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity,
                    const CEntityGOC& target) const override;

private:
  const SLdrTargetSelectorOverCollision& GetData() const {
    return static_cast< const SLdrTargetSelectorOverCollision& >(*mProperties);
  }

  rstl::rc_ptr< ICollisionFilter > mFilter;
};
CHECK_SIZEOF(CTargetSelectorOverCollision, 0x28);
