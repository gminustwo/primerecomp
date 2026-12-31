#include "MetroidPrime/Typedefs/KnockbackReactionLogic/CKnockbackReactionLogic_FrontSnap.hpp"

CKnockbackReactionLogic_FrontSnap::CKnockbackReactionLogic_FrontSnap(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IKnockbackReactionLogic(properties) {}

CKnockbackReactionLogic_FrontSnap::~CKnockbackReactionLogic_FrontSnap() {}

TYPEDEF_CLASS_SOURCE(KnockbackReactionLogic_FrontSnap, 0xd24f5784)
TYPEDEF_CLASS_BUILDS(KnockbackReactionLogic_FrontSnap, KnockbackReactionLogic)

NContactUtils::EContactZone CKnockbackReactionLogic_FrontSnap::CalculateContactZone(
    const CAnimationControllerProxy& proxy, const CActorModuleMovement& movement, const CStateManager& mgr,
    TUniqueId id, NContactUtils::EContactZone zone, const CDamageDescriptor& damage) const {
  return NContactUtils::EContactZone(3);
}
