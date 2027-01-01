#include "MetroidPrime/Typedefs/HitReactionLogic/CHitReactionLogic_Creature.hpp"

#include "MetroidPrime/CDamageInfo.hpp"
#include "MetroidPrime/NGOCUtils.hpp"

CHitReactionLogic_Creature::CHitReactionLogic_Creature(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IHitReactionLogic(properties) {}

CHitReactionLogic_Creature::~CHitReactionLogic_Creature() {}

TYPEDEF_CLASS_SOURCE(HitReactionLogic_Creature, 0x4390e231)
TYPEDEF_CLASS_BUILDS(HitReactionLogic_Creature, HitReactionLogic)

bool CHitReactionLogic_Creature::ShouldSnapBasedOnContactZone(NContactUtils::EContactZone zone) const {
  return GetData().mSnap;
}

NContactUtils::EContactZone CHitReactionLogic_Creature::CalculateContactZone(const CAnimationControllerProxy& proxy,
                                                                             const CCreatureMovementGOC& movement,
                                                                             const CStateManager& mgr, TUniqueId id,
                                                                             NContactUtils::EContactZone zone,
                                                                             const CDamageDescriptor& damage) const {
  return NGOCUtils::GetCreatureBaseGOCById(id, mgr) != nullptr ? zone : NContactUtils::kCZ_Unknown3;
}

bool CHitReactionLogic_Creature::ShouldUseProceduralKnockback() const {
  return GetData().mUseProceduralKnockback && GetData().mProceduralKnockbackDuration > 0.f;
}

float CHitReactionLogic_Creature::ProceduralKnockbackDistance(const rstl::optional_object< CDamageInfo >& info) const {
  return info.valid() ? info->GetKnockbackSpeed() * GetData().mProceduralKnockbackDuration : 0.f;
}

float CHitReactionLogic_Creature::ProceduralKnockbackDuration() const { return GetData().mProceduralKnockbackDuration; }
