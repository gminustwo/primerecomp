#pragma once

#include "MetroidPrime/ScriptLoader/SLdrHitReactionLogic_StdSnapAI.hpp"
#include "MetroidPrime/Typedefs/HitReactionLogic/IHitReactionLogic.hpp"

class CHitReactionLogic_StdSnapAI : public IHitReactionLogic {
public:
  CHitReactionLogic_StdSnapAI(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CHitReactionLogic_StdSnapAI() override;

  TYPEDEF_CLASS(HitReactionLogic_StdSnapAI);

  bool ShouldSnapBasedOnContactZone(NContactUtils::EContactZone zone) const override;
  NContactUtils::EContactZone CalculateContactZone(const CAnimationControllerProxy& proxy,
                                                   const CCreatureMovementGOC& movement, const CStateManager& mgr,
                                                   TUniqueId id, NContactUtils::EContactZone zone,
                                                   const CDamageDescriptor& damage) const override;
  bool ShouldUseProceduralKnockback() const override;
  float ProceduralKnockbackDistance(const rstl::optional_object< CDamageInfo >& info) const override;
  float ProceduralKnockbackDuration() const override;

private:
  const SLdrHitReactionLogic_StdSnapAI& GetData() const {
    return static_cast< const SLdrHitReactionLogic_StdSnapAI& >(*mProperties);
  }
};
CHECK_SIZEOF(CHitReactionLogic_StdSnapAI, 0x18);
