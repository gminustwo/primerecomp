#include "MetroidPrime/Typedefs/CollisionFilterType/CCollisionFilterInclude.hpp"

#include "Collision/CIncludeCollisionFilter.hpp"
#include "MetroidPrime/NCollisionFilterUtils.hpp"
#include "rstl/ncrc_ptr.hpp"

CCollisionFilterInclude::CCollisionFilterInclude(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICollisionFilterType(properties) {}

CCollisionFilterInclude::~CCollisionFilterInclude() {}

TYPEDEF_CLASS_SOURCE(CollisionFilterInclude, 0x2d0a9dd3)
TYPEDEF_CLASS_BUILDS(CollisionFilterInclude, CollisionFilterType)

rstl::rc_ptr< ICollisionFilter > CCollisionFilterInclude::BuildFilter() {
  const CCollisionBehaviorList behaviors =
      NCollisionFilterUtils::build_collision_behavior_list(GetData().mCollisionFilterMaterials.mCollisionBehaviors);
  const CCollisionFilterList filters =
      NCollisionFilterUtils::build_collision_filter_list(GetData().mCollisionFilterMaterials.mCollisionFilters);
  return rstl::make_ncrc_ptr< CIncludeCollisionFilter >(behaviors, filters);
}
