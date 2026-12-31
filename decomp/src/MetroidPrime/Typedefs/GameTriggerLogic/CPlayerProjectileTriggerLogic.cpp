#include "MetroidPrime/Typedefs/GameTriggerLogic/CPlayerProjectileTriggerLogic.hpp"

#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CTouchManager.hpp"
#include "MetroidPrime/Components/IProjectileGOC.hpp"
#include "MetroidPrime/NGOCUtils.hpp"

CPlayerProjectileTriggerLogic::CPlayerProjectileTriggerLogic(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IGameTriggerLogic(properties) {}

CPlayerProjectileTriggerLogic::~CPlayerProjectileTriggerLogic() {}

TYPEDEF_CLASS_SOURCE(PlayerProjectileTriggerLogic, 0xd6cd268f)
TYPEDEF_CLASS_BUILDS(PlayerProjectileTriggerLogic, GameTriggerLogic)

void CPlayerProjectileTriggerLogic::Initialize(CStateManager& mgr, CTouchableTriggerGOC& trigger) {
  trigger.TouchedByTags().TrySetBitValue(mgr.TouchManager()->ProjectileTag(), true);
}

NTouchableTriggerUtils::EInhabitantType
CPlayerProjectileTriggerLogic::PassesTouchLogic(const CStateManager& mgr, const ITouchableGOC& other,
                                                NTouchableTriggerUtils::EInhabitantContext context) const {
  const CStateManagerObject& objects = mgr.GetObjectManager();
  const TUniqueId id =
      other.EntityGOC()->GetFirstComponentByInterfaceType(objects, EComponentInterfaceType(0x49ad3e69));
  if (id != kInvalidUniqueId) {
    if (const CGameObjectComponent* component = const_cast< CStateManager& >(mgr).ObjectManager().ComponentById(id)) {
      const TUniqueId originator = static_cast< const IProjectileGOC* >(component)->GetOriginatorEntityId();
      const CEntityGOC* entity = NGOCUtils::GetRepresentativeEntity(originator, mgr);
      if (entity != nullptr && entity->IsPlayer()) {
        return NTouchableTriggerUtils::kIT_Object;
      }
    }
  }
  return NTouchableTriggerUtils::kIT_None;
}
