#include "MetroidPrime/Typedefs/HitReactionLogic/CHitReactionLogic_NoSnap.hpp"

#include "MetroidPrime/CAnimationControllerProxy.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"

CHitReactionLogic_NoSnap::CHitReactionLogic_NoSnap(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IHitReactionLogic(properties) {}

CHitReactionLogic_NoSnap::~CHitReactionLogic_NoSnap() {}

TYPEDEF_CLASS_SOURCE(HitReactionLogic_NoSnap, 0x1e36cc71)
TYPEDEF_CLASS_BUILDS(HitReactionLogic_NoSnap, HitReactionLogic)

bool CHitReactionLogic_NoSnap::ShouldSnapBasedOnContactZone(NContactUtils::EContactZone zone) const { return false; }

NContactUtils::EContactZone CHitReactionLogic_NoSnap::CalculateContactZone(const CAnimationControllerProxy& proxy,
                                                                           const CCreatureMovementGOC& movement,
                                                                           const CStateManager& mgr, TUniqueId id,
                                                                           NContactUtils::EContactZone zone,
                                                                           const CDamageDescriptor& damage) const {
  if (zone > NContactUtils::kCZ_Unknown2) {
    return zone;
  }
  const CGameObjectComponent* component = mgr.GetObjectManager().GetComponentById(id);
  const CEntityGOC* other = component != nullptr ? component->EntityGOC() : nullptr;
  if (other == nullptr) {
    return NContactUtils::kCZ_Unknown3;
  }
  return NContactUtils::GetAnimationContactZone(mgr, proxy.GetEntity(), *other, NContactUtils::kUTB_No,
                                                rstl::optional_object< CTransform4f >());
}

bool CHitReactionLogic_NoSnap::ShouldUseProceduralKnockback() const { return false; }

float CHitReactionLogic_NoSnap::ProceduralKnockbackDistance(const rstl::optional_object< CDamageInfo >& info) const {
  return 0.f;
}

float CHitReactionLogic_NoSnap::ProceduralKnockbackDuration() const { return 0.f; }
