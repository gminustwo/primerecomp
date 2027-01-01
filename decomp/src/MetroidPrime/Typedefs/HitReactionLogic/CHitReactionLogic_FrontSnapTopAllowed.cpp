#include "MetroidPrime/Typedefs/HitReactionLogic/CHitReactionLogic_FrontSnapTopAllowed.hpp"

#include "MetroidPrime/CAnimationControllerProxy.hpp"
#include "MetroidPrime/CDamageDescriptor.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NDamageType.hpp"

CHitReactionLogic_FrontSnapTopAllowed::CHitReactionLogic_FrontSnapTopAllowed(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IHitReactionLogic(properties) {}

CHitReactionLogic_FrontSnapTopAllowed::~CHitReactionLogic_FrontSnapTopAllowed() {}

TYPEDEF_CLASS_SOURCE(HitReactionLogic_FrontSnapTopAllowed, 0x1bedd375)
TYPEDEF_CLASS_BUILDS(HitReactionLogic_FrontSnapTopAllowed, HitReactionLogic)

bool CHitReactionLogic_FrontSnapTopAllowed::ShouldSnapBasedOnContactZone(NContactUtils::EContactZone zone) const {
  if (!GetData().mSnap) {
    return false;
  }
  return zone == NContactUtils::kCZ_Unknown3 || (GetData().mSnapTop && zone == NContactUtils::kCZ_Unknown1);
}

bool CHitReactionLogic_FrontSnapTopAllowed::ShouldUseProceduralKnockback() const { return false; }

float CHitReactionLogic_FrontSnapTopAllowed::ProceduralKnockbackDistance(
    const rstl::optional_object< CDamageInfo >& info) const {
  return 0.f;
}

float CHitReactionLogic_FrontSnapTopAllowed::ProceduralKnockbackDuration() const { return 0.f; }

// Those the player can hit it in. The name is a guess.
static const NContactUtils::TContactZones skPlayerZones(ushort(1 << NContactUtils::kCZ_Unknown1 |
                                                               1 << NContactUtils::kCZ_Unknown3));

static inline const CEntityGOC* GetEntity(const CStateManager& mgr, TUniqueId id) {
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(id);
  return component != nullptr ? component->EntityGOC() : nullptr;
}

NContactUtils::EContactZone CHitReactionLogic_FrontSnapTopAllowed::CalculateContactZone(
    const CAnimationControllerProxy& proxy, const CCreatureMovementGOC& movement, const CStateManager& mgr,
    TUniqueId id, NContactUtils::EContactZone zone, const CDamageDescriptor& damage) const {
  if (damage.GetWeaponType() == NDamageType::AttackType_Generic() ||
      damage.GetWeaponType() == NDamageType::AttackType_Creature_Ranged()) {
    if (zone > NContactUtils::kCZ_Unknown2) {
      return zone;
    }
    const CEntityGOC* const other = GetEntity(mgr, id);
    return other != nullptr ? NContactUtils::GetAnimationContactZone(mgr, proxy.GetEntity(), *other,
                                                                     NContactUtils::kUTB_No,
                                                                     rstl::optional_object< CTransform4f >())
                            : zone;
  }
  const CEntityGOC* const other = GetEntity(mgr, id);
  return other != nullptr && other->IsPlayer() && skPlayerZones.Has(zone) ? zone : NContactUtils::kCZ_Unknown3;
}
