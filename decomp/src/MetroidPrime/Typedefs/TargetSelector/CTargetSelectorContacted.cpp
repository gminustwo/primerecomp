#include "MetroidPrime/Typedefs/TargetSelector/CTargetSelectorContacted.hpp"

#include "MetroidPrime/CContactResult.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/Components/IProjectileGOC.hpp"
#include "MetroidPrime/NEntityUtils.hpp"

CTargetSelectorContacted::CTargetSelectorContacted(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITargetSelector(properties) {}

CTargetSelectorContacted::~CTargetSelectorContacted() {}

TYPEDEF_CLASS_SOURCE(TargetSelectorContacted, 0x67539b1c)
TYPEDEF_CLASS_BUILDS(TargetSelectorContacted, TargetSelector)

void CTargetSelectorContacted::Configure(const CStateManager& mgr, const CCreatureTargetingGOC& targeting,
                                         const CEntityGOC& entity) {}

bool CTargetSelectorContacted::IsTargetable(const CStateManager& mgr, const CCreatureTargetingGOC& targeting,
                                            const CEntityGOC& entity, const CEntityGOC& target) const {
  for (const CContactResult& contact : targeting.GetContacts()) {
    if (contact.mTypes.GetBits() == 1 ||
        !((CContactResult::skDamagedContactTypes.GetBits() & contact.mTypes.GetBits()) ||
          (CCreatureTargetingGOC::skAlertingContactTypes.GetBits() & contact.mTypes.GetBits()) ||
          (CContactResult::skHitReactionRequest.GetBits() & contact.mTypes.GetBits()))) {
      continue;
    }
    const TUniqueId id = target.GetUniqueId();
    if (contact.x168_ == id || contact.x16c_ == id || contact.mDamageInfo.GetOriginatorId() == id) {
      return true;
    }
    const CGameObjectComponent* component = mgr.GetObjectManager().GetComponentById(contact.mDamageInfo.GetOriginatorId());
    const CEntityGOC* from = component ? component->EntityGOC() : nullptr;
    const IProjectileGOC* projectile = from ? NEntityUtils::GetProjectileGOC(mgr, *from) : nullptr;
    if (projectile && target.GetUniqueId() == projectile->GetOriginatorEntityId()) { // who fired it
      return true;
    }
  }
  return false;
}
