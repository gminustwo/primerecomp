#include "MetroidPrime/Typedefs/PlatformRiderJumpMomentumOverride/CPendulumJumpMomentumOverride.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CActorCollisionGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorCollision.hpp"

CPendulumJumpMomentumOverride::CPendulumJumpMomentumOverride(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IPlatformRiderJumpMomentumOverride(properties) {}

CPendulumJumpMomentumOverride::~CPendulumJumpMomentumOverride() {}

TYPEDEF_CLASS_SOURCE(PendulumJumpMomentumOverride, 0x6f0ca389)
TYPEDEF_CLASS_BUILDS(PendulumJumpMomentumOverride, PlatformRiderJumpMomentumOverride)

CVector3f CPendulumJumpMomentumOverride::GetOverrideJumpVelocity(CStateManager& mgr, const CActorCollisionGOC& platform,
                                                                 const CVector3f& velocity) const {
  const SLdrPlatformRiderPhysicsOptions& options = platform.GetProperties().mPlatformRiderPhysicsOptions;
  CVector3f result = CVector3f::skZeroVector;
  const float up = velocity.GetY();
  if ((options.mKeepUpwardMomentum && up > 0.f) || (options.mKeepDownwardMomentum && up < 0.f)) {
    result.SetY(up);
  }
  if (__builtin_fabsf(velocity.GetX()) < 0.00001f || !options.mKeepSidewaysMomentum) {
    return result;
  }
  const CVector3f direction = CVector3f(velocity.GetX(), velocity.GetY(), 0.f).AsNormalizedOrZero();
  if (direction.GetZ() == 0.f && direction.GetX() == 0.f && direction.GetY() == 0.f) {
    return result;
  }
  // The angle at which it swings, to each side of straight down.
  const bool right = velocity.GetX() >= 0.f;
  const CMayaSpline& spline = right ? GetData().mRightSpline : GetData().mLeftSpline;
  if (spline.GetKnotCount() == 0) {
    return result;
  }
  const CVector3f across = right ? CVector3f::Cross(CVector3f::skForwardVector, direction)
                                 : CVector3f::Cross(direction, CVector3f::skForwardVector);
  const float angle = CVector3f::GetAngleDiff(across, CVector3f::skUpVector);
  const bool negative = right ? velocity.GetY() < 0.f : velocity.GetY() > 0.f;
  const float most = spline.EvaluateAt(negative ? angle * -57.295776f : angle * 57.295776f, nullptr);
  result.SetX(CMath::Clamp(-most, velocity.GetX(), most));
  return result;
}
