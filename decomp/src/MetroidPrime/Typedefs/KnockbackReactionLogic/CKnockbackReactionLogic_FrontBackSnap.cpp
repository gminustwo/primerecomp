#include "MetroidPrime/Typedefs/KnockbackReactionLogic/CKnockbackReactionLogic_FrontBackSnap.hpp"

#include "MetroidPrime/CAnimationControllerProxy.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"

CKnockbackReactionLogic_FrontBackSnap::CKnockbackReactionLogic_FrontBackSnap(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IKnockbackReactionLogic(properties) {}

CKnockbackReactionLogic_FrontBackSnap::~CKnockbackReactionLogic_FrontBackSnap() {}

TYPEDEF_CLASS_SOURCE(KnockbackReactionLogic_FrontBackSnap, 0xcbd5ee5f)
TYPEDEF_CLASS_BUILDS(KnockbackReactionLogic_FrontBackSnap, KnockbackReactionLogic)

NContactUtils::EContactZone CKnockbackReactionLogic_FrontBackSnap::CalculateContactZone(
    const CAnimationControllerProxy& proxy, const CActorModuleMovement& movement, const CStateManager& mgr,
    TUniqueId id, NContactUtils::EContactZone zone, const CDamageDescriptor& damage) const {
  if (zone == NContactUtils::kCZ_Unknown3 || zone == NContactUtils::kCZ_Unknown4) {
    return zone;
  }
  const CGameObjectComponent* component = mgr.GetObjectManager().GetComponentById(id);
  const CEntityGOC* other = component != nullptr ? component->EntityGOC() : nullptr;
  if (other == nullptr) {
    return NContactUtils::kCZ_Unknown3;
  }
  return NContactUtils::GetFrontBackContactZone(mgr, proxy.GetEntity(), *other, NContactUtils::kUTB_No,
                                                rstl::optional_object< CTransform4f >());
}
