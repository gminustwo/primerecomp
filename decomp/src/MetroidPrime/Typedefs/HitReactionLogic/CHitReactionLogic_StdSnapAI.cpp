#include "MetroidPrime/Typedefs/HitReactionLogic/CHitReactionLogic_StdSnapAI.hpp"

CHitReactionLogic_StdSnapAI::CHitReactionLogic_StdSnapAI(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IHitReactionLogic(properties) {}

CHitReactionLogic_StdSnapAI::~CHitReactionLogic_StdSnapAI() {}

TYPEDEF_CLASS_SOURCE(HitReactionLogic_StdSnapAI, 0x8881b5ef)
TYPEDEF_CLASS_BUILDS(HitReactionLogic_StdSnapAI, HitReactionLogic)

bool CHitReactionLogic_StdSnapAI::ShouldSnapBasedOnContactZone(NContactUtils::EContactZone zone) const {
  return GetData().mSnap;
}

NContactUtils::EContactZone CHitReactionLogic_StdSnapAI::CalculateContactZone(const CAnimationControllerProxy& proxy,
                                                                              const CCreatureMovementGOC& movement,
                                                                              const CStateManager& mgr, TUniqueId id,
                                                                              NContactUtils::EContactZone zone,
                                                                              const CDamageDescriptor& damage) const {
  return NContactUtils::EContactZone(3);
}

bool CHitReactionLogic_StdSnapAI::ShouldUseProceduralKnockback() const { return false; }

float CHitReactionLogic_StdSnapAI::ProceduralKnockbackDistance(const rstl::optional_object< CDamageInfo >& info) const {
  return 0.f;
}

float CHitReactionLogic_StdSnapAI::ProceduralKnockbackDuration() const { return 0.f; }
