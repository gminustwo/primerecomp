#pragma once

#include "MetroidPrime/ScriptLoader/SLdrPendulumJumpMomentumOverride.hpp"
#include "MetroidPrime/Typedefs/PlatformRiderJumpMomentumOverride/IPlatformRiderJumpMomentumOverride.hpp"

class CPendulumJumpMomentumOverride : public IPlatformRiderJumpMomentumOverride {
public:
  CPendulumJumpMomentumOverride(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CPendulumJumpMomentumOverride() override;

  TYPEDEF_CLASS(PendulumJumpMomentumOverride);

  CVector3f GetOverrideJumpVelocity(CStateManager& mgr, const CActorCollisionGOC& platform,
                                    const CVector3f& velocity) const override;

private:
  const SLdrPendulumJumpMomentumOverride& GetData() const {
    return static_cast< const SLdrPendulumJumpMomentumOverride& >(*mProperties);
  }
};
CHECK_SIZEOF(CPendulumJumpMomentumOverride, 0x18);
