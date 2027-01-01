#include "MetroidPrime/Typedefs/TargetSelector/CTargetSelectorPosture.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCreatureChangePostureBehaviorGOC.hpp"

CTargetSelectorPosture::CTargetSelectorPosture(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITargetSelector(properties) {}

CTargetSelectorPosture::~CTargetSelectorPosture() {}

TYPEDEF_CLASS_SOURCE(TargetSelectorPosture, 0xdb7c5a5e)
TYPEDEF_CLASS_BUILDS(TargetSelectorPosture, TargetSelector)

void CTargetSelectorPosture::Configure(const CStateManager& mgr, const CCreatureTargetingGOC& targeting,
                                       const CEntityGOC& entity) {}

bool CTargetSelectorPosture::IsTargetable(const CStateManager& mgr, const CCreatureTargetingGOC& targeting,
                                          const CEntityGOC& entity, const CEntityGOC& target) const {
  const TUniqueId id =
      (GetData().mCheckSelf ? entity : target)
          .GetFirstComponentByComponentType(EGOComponentType(0x97422c3f)); // CCreatureChangePostureBehaviorGOC
  const CGameObjectComponent* component =
      id != kInvalidUniqueId ? const_cast< CStateManager& >(mgr).ObjectManager().ComponentById(id) : nullptr;
  if (!component) {
    return !GetData().mCheckSelf; // a target without postures will do
  }
  return static_cast< const CCreatureChangePostureBehaviorGOC* >(component)->GetPosture() == GetData().mPosture;
}
