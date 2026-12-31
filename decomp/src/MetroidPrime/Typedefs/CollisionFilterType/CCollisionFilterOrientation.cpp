#include "MetroidPrime/Typedefs/CollisionFilterType/CCollisionFilterOrientation.hpp"

#include "MetroidPrime/NCollisionFilterUtils.hpp"

CCollisionFilterOrientation::CCollisionFilterOrientation(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICollisionFilterType(properties) {}

CCollisionFilterOrientation::~CCollisionFilterOrientation() {}

TYPEDEF_CLASS_SOURCE(CollisionFilterOrientation, 0x8683448a)
TYPEDEF_CLASS_BUILDS(CollisionFilterOrientation, CollisionFilterType)

rstl::rc_ptr< ICollisionFilter > CCollisionFilterOrientation::BuildFilter() {
  return NCollisionFilterUtils::build_collision_filter(GetData().mCollisionOrientations);
}
