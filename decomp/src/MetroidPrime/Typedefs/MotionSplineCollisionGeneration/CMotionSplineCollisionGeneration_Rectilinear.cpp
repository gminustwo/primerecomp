#include "MetroidPrime/Typedefs/MotionSplineCollisionGeneration/CMotionSplineCollisionGeneration_Rectilinear.hpp"

#include "Collision/NCollisionUtils.hpp"
#include "MetroidPrime/NCollisionFilterUtils.hpp"
#include "MetroidPrime/Typedefs/MotionSplineCollisionGeneration/SplineCollision.hpp"

CMotionSplineCollisionGeneration_Rectilinear::CMotionSplineCollisionGeneration_Rectilinear(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IMotionSplineCollisionGeneration(properties)
, mMaterial(NCollisionFilterUtils::build_collision_material(GetData().mCollisionMaterial)) {}

CMotionSplineCollisionGeneration_Rectilinear::~CMotionSplineCollisionGeneration_Rectilinear() {}

TYPEDEF_CLASS_SOURCE(MotionSplineCollisionGeneration_Rectilinear, 0x86bfc871)
TYPEDEF_CLASS_BUILDS(MotionSplineCollisionGeneration_Rectilinear, MotionSplineCollisionGeneration)

TPhysicsObjectId CMotionSplineCollisionGeneration_Rectilinear::BuildCollisionForSpline(
    CStateManager& mgr, const CGameObjectComponent& component, const CMotionSpline& spline) const {
  return CreateSplineCollision(
      mgr, component,
      NCollisionUtils::BuildCollisionMeshTreeForSpline(spline, GetData().x3c_, GetData().x38_, GetData().x34_,
                                                       WithOrientation(mMaterial, 0), WithOrientation(mMaterial, 2),
                                                       WithOrientation(mMaterial, 1)));
}
