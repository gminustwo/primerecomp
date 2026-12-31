#include "MetroidPrime/Typedefs/HitReactionLogic/CHitReactionLogic_FrontBack.hpp"

#include "MetroidPrime/CAnimationControllerProxy.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"

CHitReactionLogic_FrontBack::CHitReactionLogic_FrontBack(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IHitReactionLogic(properties) {}

CHitReactionLogic_FrontBack::~CHitReactionLogic_FrontBack() {}

TYPEDEF_CLASS_SOURCE(HitReactionLogic_FrontBack, 0xe1f817e6)
TYPEDEF_CLASS_BUILDS(HitReactionLogic_FrontBack, HitReactionLogic)

bool CHitReactionLogic_FrontBack::ShouldSnapBasedOnContactZone(NContactUtils::EContactZone zone) const {
  return GetData().mSnap;
}

NContactUtils::EContactZone CHitReactionLogic_FrontBack::CalculateContactZone(const CAnimationControllerProxy& proxy,
                                                                              const CCreatureMovementGOC& movement,
                                                                              const CStateManager& mgr, TUniqueId id,
                                                                              NContactUtils::EContactZone zone,
                                                                              const CDamageDescriptor& damage) const {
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

bool CHitReactionLogic_FrontBack::ShouldUseProceduralKnockback() const { return false; }

float CHitReactionLogic_FrontBack::ProceduralKnockbackDistance(const rstl::optional_object< CDamageInfo >& info) const {
  return 0.f;
}

float CHitReactionLogic_FrontBack::ProceduralKnockbackDuration() const { return 0.f; }
