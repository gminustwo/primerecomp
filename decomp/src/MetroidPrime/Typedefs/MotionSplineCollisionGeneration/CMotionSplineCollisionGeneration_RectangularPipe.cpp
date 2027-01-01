#include "MetroidPrime/Typedefs/MotionSplineCollisionGeneration/CMotionSplineCollisionGeneration_RectangularPipe.hpp"

#include "Collision/NCollisionUtils.hpp"
#include "MetroidPrime/NCollisionFilterUtils.hpp"
#include "MetroidPrime/Typedefs/MotionSplineCollisionGeneration/SplineCollision.hpp"

CMotionSplineCollisionGeneration_RectangularPipe::CMotionSplineCollisionGeneration_RectangularPipe(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IMotionSplineCollisionGeneration(properties)
, mMaterial(NCollisionFilterUtils::build_collision_material(GetData().mCollisionMaterial)) {}

CMotionSplineCollisionGeneration_RectangularPipe::~CMotionSplineCollisionGeneration_RectangularPipe() {}

TYPEDEF_CLASS_SOURCE(MotionSplineCollisionGeneration_RectangularPipe, 0xc2e75fbb)
TYPEDEF_CLASS_BUILDS(MotionSplineCollisionGeneration_RectangularPipe, MotionSplineCollisionGeneration)

TPhysicsObjectId CMotionSplineCollisionGeneration_RectangularPipe::BuildCollisionForSpline(
    CStateManager& mgr, const CGameObjectComponent& component, const CMotionSpline& spline) const {
  return CreateSplineCollision(mgr, component,
                               NCollisionUtils::BuildCollisionMeshTreeForSplineRectangularPipe(
                                   spline, component.EntityGOC()->Placement().mTransform.GetColumn(1), GetData().x34_,
                                   GetData().x38_, GetData().x3c_, __builtin_bit_cast(float, GetData().x40_),
                                   WithOrientation(mMaterial, 3)));
}
