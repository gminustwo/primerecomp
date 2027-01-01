#pragma once

#include "MetroidPrime/ScriptLoader/SLdrHitReactionLogic_FrontSnapTopAllowed.hpp"
#include "MetroidPrime/Typedefs/HitReactionLogic/IHitReactionLogic.hpp"

class CHitReactionLogic_FrontSnapTopAllowed : public IHitReactionLogic {
public:
  CHitReactionLogic_FrontSnapTopAllowed(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CHitReactionLogic_FrontSnapTopAllowed() override;

  TYPEDEF_CLASS(HitReactionLogic_FrontSnapTopAllowed);

  bool ShouldSnapBasedOnContactZone(NContactUtils::EContactZone zone) const override;
  NContactUtils::EContactZone CalculateContactZone(const CAnimationControllerProxy& proxy,
                                                   const CCreatureMovementGOC& movement, const CStateManager& mgr,
                                                   TUniqueId id, NContactUtils::EContactZone zone,
                                                   const CDamageDescriptor& damage) const override;
  bool ShouldUseProceduralKnockback() const override;
  float ProceduralKnockbackDistance(const rstl::optional_object< CDamageInfo >& info) const override;
  float ProceduralKnockbackDuration() const override;

private:
  const SLdrHitReactionLogic_FrontSnapTopAllowed& GetData() const {
    return static_cast< const SLdrHitReactionLogic_FrontSnapTopAllowed& >(*mProperties);
  }
};
CHECK_SIZEOF(CHitReactionLogic_FrontSnapTopAllowed, 0x18);
