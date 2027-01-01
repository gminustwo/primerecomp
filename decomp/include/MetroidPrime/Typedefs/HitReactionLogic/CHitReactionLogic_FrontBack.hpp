#pragma once

#include "MetroidPrime/ScriptLoader/SLdrHitReactionLogic_FrontBack.hpp"
#include "MetroidPrime/Typedefs/HitReactionLogic/IHitReactionLogic.hpp"

class CHitReactionLogic_FrontBack : public IHitReactionLogic {
public:
  CHitReactionLogic_FrontBack(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CHitReactionLogic_FrontBack() override;

  TYPEDEF_CLASS(HitReactionLogic_FrontBack);

  bool ShouldSnapBasedOnContactZone(NContactUtils::EContactZone zone) const override;
  NContactUtils::EContactZone CalculateContactZone(const CAnimationControllerProxy& proxy,
                                                   const CCreatureMovementGOC& movement, const CStateManager& mgr,
                                                   TUniqueId id, NContactUtils::EContactZone zone,
                                                   const CDamageDescriptor& damage) const override;
  bool ShouldUseProceduralKnockback() const override;
  float ProceduralKnockbackDistance(const rstl::optional_object< CDamageInfo >& info) const override;
  float ProceduralKnockbackDuration() const override;

private:
  const SLdrHitReactionLogic_FrontBack& GetData() const {
    return static_cast< const SLdrHitReactionLogic_FrontBack& >(*mProperties);
  }
};
CHECK_SIZEOF(CHitReactionLogic_FrontBack, 0x18);
