#pragma once

#include "MetroidPrime/ScriptLoader/SLdrHitReactionLogic_Creature.hpp"
#include "MetroidPrime/Typedefs/HitReactionLogic/IHitReactionLogic.hpp"

class CHitReactionLogic_Creature : public IHitReactionLogic {
public:
  CHitReactionLogic_Creature(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CHitReactionLogic_Creature() override;

  TYPEDEF_CLASS(HitReactionLogic_Creature);

  bool ShouldSnapBasedOnContactZone(NContactUtils::EContactZone zone) const override;
  NContactUtils::EContactZone CalculateContactZone(const CAnimationControllerProxy& proxy,
                                                   const CCreatureMovementGOC& movement, const CStateManager& mgr,
                                                   TUniqueId id, NContactUtils::EContactZone zone,
                                                   const CDamageDescriptor& damage) const override;
  bool ShouldUseProceduralKnockback() const override;
  float ProceduralKnockbackDistance(const rstl::optional_object< CDamageInfo >& info) const override;
  float ProceduralKnockbackDuration() const override;

private:
  const SLdrHitReactionLogic_Creature& GetData() const {
    return static_cast< const SLdrHitReactionLogic_Creature& >(*mProperties);
  }
};
CHECK_SIZEOF(CHitReactionLogic_Creature, 0x18);
