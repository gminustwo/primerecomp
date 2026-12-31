#pragma once

#include "Collision/ICollisionFilter.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CTargetFilter.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTargetSelectorLineOfSight.hpp"
#include "MetroidPrime/Typedefs/TargetSelector/ITargetSelector.hpp"
#include "rstl/rc_ptr.hpp"

// What it could see: near enough, inside a shape as wide and as high as two curves say, and nothing in between.
class CTargetSelectorLineOfSight : public ITargetSelector {
public:
  CTargetSelectorLineOfSight(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CTargetSelectorLineOfSight() override;

  TYPEDEF_CLASS(TargetSelectorLineOfSight);

  void Configure(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity) override;
  bool IsTargetable(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, const CEntityGOC& entity,
                    const CEntityGOC& target) const override;

  CTransform4f GetRaycastOriginTransform(const CStateManager& mgr, const CEntityGOC& entity) const;
  // height: where on it to look, from its feet (0) to its top (1).
  bool CanSeeTarget(const CStateManager& mgr, const CTransform4f& from, const CEntityGOC& target, float height) const;

private:
  const SLdrTargetSelectorLineOfSight& GetData() const {
    return static_cast< const SLdrTargetSelectorLineOfSight& >(*mProperties);
  }

  rstl::rc_ptr< ICollisionFilter > mFilter;
  CTargetFilter mTargetFilter;
  int mNode; // it looks from here; -1 for the whole
};
CHECK_SIZEOF(CTargetSelectorLineOfSight, 0x30);
