#include "MetroidPrime/Typedefs/PlatformRiderJumpMomentumOverride/CSplineMotionTimeJumpMomentumOverride.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CActorCollisionGOC.hpp"
#include "MetroidPrime/Components/CSplineMotionGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorCollision.hpp"

CSplineMotionTimeJumpMomentumOverride::CSplineMotionTimeJumpMomentumOverride(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IPlatformRiderJumpMomentumOverride(properties) {}

CSplineMotionTimeJumpMomentumOverride::~CSplineMotionTimeJumpMomentumOverride() {}

TYPEDEF_CLASS_SOURCE(SplineMotionTimeJumpMomentumOverride, 0x44d912a5)
TYPEDEF_CLASS_BUILDS(SplineMotionTimeJumpMomentumOverride, PlatformRiderJumpMomentumOverride)

CVector3f CSplineMotionTimeJumpMomentumOverride::GetOverrideJumpVelocity(CStateManager& mgr,
                                                                         const CActorCollisionGOC& platform,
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
  if (GetData().mSpline.GetKnotCount() == 0) {
    return result;
  }
  const CStateManagerObject& objects = mgr.ObjectManager();
  const CSplineMotionGOC* motion = CSplineMotionGOC::CastToConstPtr(objects.GetComponentById(
      platform.EntityGOC()->GetFirstComponentByInterfaceType(objects, EComponentInterfaceType(0x2c4f2d31))));
  if (!motion) {
    return result;
  }
  const float most = GetData().mSpline.EvaluateAt(motion->GetTime(), nullptr);
  result.SetX(CMath::Clamp(-most, velocity.GetX(), most));
  return result;
}
