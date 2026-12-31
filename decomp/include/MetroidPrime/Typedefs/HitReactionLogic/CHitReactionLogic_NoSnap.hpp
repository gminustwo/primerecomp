#pragma once

#include "MetroidPrime/ScriptLoader/SLdrHitReactionLogic_NoSnap.hpp"
#include "MetroidPrime/Typedefs/HitReactionLogic/IHitReactionLogic.hpp"

class CHitReactionLogic_NoSnap : public IHitReactionLogic {
public:
  CHitReactionLogic_NoSnap(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CHitReactionLogic_NoSnap() override;

  TYPEDEF_CLASS(HitReactionLogic_NoSnap);

  bool ShouldSnapBasedOnContactZone(NContactUtils::EContactZone zone) const override;
  NContactUtils::EContactZone CalculateContactZone(const CAnimationControllerProxy& proxy,
                                                   const CCreatureMovementGOC& movement, const CStateManager& mgr,
                                                   TUniqueId id, NContactUtils::EContactZone zone,
                                                   const CDamageDescriptor& damage) const override;
  bool ShouldUseProceduralKnockback() const override;
  float ProceduralKnockbackDistance(const rstl::optional_object< CDamageInfo >& info) const override;
  float ProceduralKnockbackDuration() const override;
};
CHECK_SIZEOF(CHitReactionLogic_NoSnap, 0x18);
