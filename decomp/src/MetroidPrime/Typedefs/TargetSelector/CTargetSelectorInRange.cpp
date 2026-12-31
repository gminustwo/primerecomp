#include "MetroidPrime/Typedefs/TargetSelector/CTargetSelectorInRange.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"

CTargetSelectorInRange::CTargetSelectorInRange(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITargetSelector(properties), mDistanceSquared(0.f), mKeepDistanceSquared(0.f) {}

CTargetSelectorInRange::~CTargetSelectorInRange() {}

TYPEDEF_CLASS_SOURCE(TargetSelectorInRange, 0x02d8474c)
TYPEDEF_CLASS_BUILDS(TargetSelectorInRange, TargetSelector)

void CTargetSelectorInRange::Configure(const CStateManager& mgr, const CCreatureTargetingGOC& targeting,
                                       const CEntityGOC& entity) {
  CacheDistancesSquared();
}

bool CTargetSelectorInRange::IsTargetable(const CStateManager& mgr, const CCreatureTargetingGOC& targeting,
                                          const CEntityGOC& entity, const CEntityGOC& target) const {
  const CVector3f offset = target.Placement().mTranslation - entity.Placement().mTranslation;
  const bool isTarget = targeting.GetTargetId() == target.GetEntityUniqueId();
  return offset.GetX() * offset.GetX() + offset.GetY() * offset.GetY() + offset.GetZ() * offset.GetZ() <=
         (isTarget ? mKeepDistanceSquared : mDistanceSquared);
}

void CTargetSelectorInRange::CacheDistancesSquared() {
  mDistanceSquared = GetData().mDistance * GetData().mDistance;
  mKeepDistanceSquared = (GetData().mDistance + GetData().mExtraDistanceForTarget) *
                         (GetData().mDistance + GetData().mExtraDistanceForTarget);
}
