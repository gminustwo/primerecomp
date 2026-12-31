#include "MetroidPrime/Typedefs/TargetSelector/CTargetSelectorLinked.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAiTargetGOC.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "rstl/vector.hpp"

static bool Contains(const rstl::vector< TUniqueId >& ids, TUniqueId wanted) {
  for (const TUniqueId& id : ids) {
    if (id == wanted) {
      return true;
    }
  }
  return false;
}

CTargetSelectorLinked::CTargetSelectorLinked(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITargetSelector(properties) {}

CTargetSelectorLinked::~CTargetSelectorLinked() {}

TYPEDEF_CLASS_SOURCE(TargetSelectorLinked, 0x755342c6)
TYPEDEF_CLASS_BUILDS(TargetSelectorLinked, TargetSelector)

void CTargetSelectorLinked::Configure(const CStateManager& mgr, const CCreatureTargetingGOC& targeting,
                                      const CEntityGOC& entity) {}

bool CTargetSelectorLinked::IsTargetable(const CStateManager& mgr, const CCreatureTargetingGOC& targeting,
                                         const CEntityGOC& entity, const CEntityGOC& target) const {
  rstl::vector< TUniqueId > linked;
  targeting.FindLinkedTargetObjects(mgr.GetObjectManager(), linked);
  if (!Contains(linked, target.GetUniqueId())) {
    if (!GetData().mAllowMatchingTypes) {
      return false;
    }
    const TUniqueId id = target.GetFirstComponentByInterfaceType(mgr.GetObjectManager(),
                                                                 EComponentInterfaceType(0x9e20d0af)); // CAiTargetGOC
    const CGameObjectComponent* component = mgr.GetObjectManager().GetComponentById(id);
    if (!component || !static_cast< const CAiTargetGOC* >(component)->GetTargetTypes().AnyMatchingSetBits(
                          targeting.GetTargetTypes())) {
      return false;
    }
  }
  const CVector3f offset = entity.Placement().mTranslation - target.Placement().mTranslation;
  return offset.GetX() * offset.GetX() + offset.GetY() * offset.GetY() + offset.GetZ() * offset.GetZ() <=
         GetData().mMaxDistance * GetData().mMaxDistance;
}
