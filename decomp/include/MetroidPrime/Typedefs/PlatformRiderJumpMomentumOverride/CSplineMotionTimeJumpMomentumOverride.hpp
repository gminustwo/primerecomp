#pragma once

#include "MetroidPrime/ScriptLoader/SLdrSplineMotionTimeJumpMomentumOverride.hpp"
#include "MetroidPrime/Typedefs/PlatformRiderJumpMomentumOverride/IPlatformRiderJumpMomentumOverride.hpp"

class CSplineMotionTimeJumpMomentumOverride : public IPlatformRiderJumpMomentumOverride {
public:
  CSplineMotionTimeJumpMomentumOverride(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CSplineMotionTimeJumpMomentumOverride() override;

  TYPEDEF_CLASS(SplineMotionTimeJumpMomentumOverride);

  CVector3f GetOverrideJumpVelocity(CStateManager& mgr, const CActorCollisionGOC& platform,
                                    const CVector3f& velocity) const override;

private:
  const SLdrSplineMotionTimeJumpMomentumOverride& GetData() const {
    return static_cast< const SLdrSplineMotionTimeJumpMomentumOverride& >(*mProperties);
  }
};
CHECK_SIZEOF(CSplineMotionTimeJumpMomentumOverride, 0x18);
