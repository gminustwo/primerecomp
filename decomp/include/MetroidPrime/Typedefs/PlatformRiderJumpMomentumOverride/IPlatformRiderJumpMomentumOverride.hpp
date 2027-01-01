#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPlatformRiderJumpMomentumOverride.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class CActorCollisionGOC;
class CStateManager;

// What a rider keeps of the platform's speed when it jumps off.
class IPlatformRiderJumpMomentumOverride : public ITypedefInterface {
public:
  IPlatformRiderJumpMomentumOverride(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IPlatformRiderJumpMomentumOverride() override;

  TYPEDEF_INTERFACE(PlatformRiderJumpMomentumOverride);

  virtual CVector3f GetOverrideJumpVelocity(CStateManager& mgr, const CActorCollisionGOC& platform,
                                            const CVector3f& velocity) const = 0;
};
CHECK_SIZEOF(IPlatformRiderJumpMomentumOverride, 0x18);
