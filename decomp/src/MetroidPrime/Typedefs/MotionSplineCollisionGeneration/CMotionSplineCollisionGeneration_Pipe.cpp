#include "MetroidPrime/Typedefs/MotionSplineCollisionGeneration/CMotionSplineCollisionGeneration_Pipe.hpp"

#include "Collision/NCollisionUtils.hpp"
#include "MetroidPrime/NCollisionFilterUtils.hpp"
#include "MetroidPrime/Typedefs/MotionSplineCollisionGeneration/SplineCollision.hpp"

CMotionSplineCollisionGeneration_Pipe::CMotionSplineCollisionGeneration_Pipe(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IMotionSplineCollisionGeneration(properties)
, mMaterial(NCollisionFilterUtils::build_collision_material(GetData().mCollisionMaterial)) {}

CMotionSplineCollisionGeneration_Pipe::~CMotionSplineCollisionGeneration_Pipe() {}

TYPEDEF_CLASS_SOURCE(MotionSplineCollisionGeneration_Pipe, 0x93a6f298)
TYPEDEF_CLASS_BUILDS(MotionSplineCollisionGeneration_Pipe, MotionSplineCollisionGeneration)

TPhysicsObjectId CMotionSplineCollisionGeneration_Pipe::BuildCollisionForSpline(CStateManager& mgr,
                                                                                const CGameObjectComponent& component,
                                                                                const CMotionSpline& spline) const {
  return CreateSplineCollision(mgr, component,
                               NCollisionUtils::BuildCollisionMeshTreeForSplinePipe(
                                   spline, component.EntityGOC()->Placement().mTransform.GetColumn(1), GetData().x3c_,
                                   GetData().x34_, GetData().x38_, __builtin_bit_cast(float, GetData().x40_),
                                   WithOrientation(mMaterial, 3), CAbsAngle::FromDegrees(GetData().mStartAngle),
                                   CAbsAngle::FromDegrees(GetData().mEndAngle)));
}
