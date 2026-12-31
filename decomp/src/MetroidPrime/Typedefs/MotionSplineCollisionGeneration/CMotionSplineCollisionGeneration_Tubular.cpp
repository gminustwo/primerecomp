#include "MetroidPrime/Typedefs/MotionSplineCollisionGeneration/CMotionSplineCollisionGeneration_Tubular.hpp"

#include "Collision/NCollisionUtils.hpp"
#include "MetroidPrime/NCollisionFilterUtils.hpp"
#include "MetroidPrime/Typedefs/MotionSplineCollisionGeneration/SplineCollision.hpp"

CMotionSplineCollisionGeneration_Tubular::CMotionSplineCollisionGeneration_Tubular(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IMotionSplineCollisionGeneration(properties)
, mMaterial(NCollisionFilterUtils::build_collision_material(GetData().mCollisionMaterial)) {}

CMotionSplineCollisionGeneration_Tubular::~CMotionSplineCollisionGeneration_Tubular() {}

TYPEDEF_CLASS_SOURCE(MotionSplineCollisionGeneration_Tubular, 0x88b2375b)
TYPEDEF_CLASS_BUILDS(MotionSplineCollisionGeneration_Tubular, MotionSplineCollisionGeneration)

TPhysicsObjectId CMotionSplineCollisionGeneration_Tubular::BuildCollisionForSpline(
    CStateManager& mgr, const CGameObjectComponent& component, const CMotionSpline& spline) const {
  return CreateSplineCollision(mgr, component,
                               NCollisionUtils::BuildCollisionMeshTreeForSplineCylinder(
                                   spline, component.EntityGOC()->Placement().mTransform.GetColumn(1), GetData().x3c_,
                                   GetData().x34_, GetData().x38_, WithOrientation(mMaterial, 3),
                                   NCollisionUtils::EGenerateUnderSpline(GetData().mGenerateUnderSpline)));
}
