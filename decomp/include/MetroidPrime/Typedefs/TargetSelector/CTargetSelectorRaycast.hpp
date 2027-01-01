#pragma once

#include "Collision/ICollisionFilter.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTargetSelectorRaycast.hpp"
#include "MetroidPrime/Typedefs/TargetSelector/ITargetSelector.hpp"
#include "rstl/rc_ptr.hpp"

class CTargetSelectorRaycast : public ITargetSelector {
public:
  CTargetSelectorRaycast(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTargetSelectorRaycast() override;

  TYPEDEF_CLASS(TargetSelectorRaycast);

  void Configure(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity) override;
  bool IsTargetable(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity,
                    const CEntityGOC& target) const override;

  TUniqueId CalculateFirstPlayerHitId(const CStateManager& mgr, const CEntityGOC& entity) const;

private:
  const SLdrTargetSelectorRaycast& GetData() const {
    return static_cast< const SLdrTargetSelectorRaycast& >(*mProperties);
  }

  CVector3f mDirection;
  rstl::rc_ptr< ICollisionFilter > mFilter;
};
CHECK_SIZEOF(CTargetSelectorRaycast, 0x38);
