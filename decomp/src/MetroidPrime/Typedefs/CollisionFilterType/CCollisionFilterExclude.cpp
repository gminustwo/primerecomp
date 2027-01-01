#include "MetroidPrime/Typedefs/CollisionFilterType/CCollisionFilterExclude.hpp"

#include "Collision/CExcludeCollisionFilter.hpp"
#include "MetroidPrime/NCollisionFilterUtils.hpp"
#include "rstl/ncrc_ptr.hpp"

CCollisionFilterExclude::CCollisionFilterExclude(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICollisionFilterType(properties) {}

CCollisionFilterExclude::~CCollisionFilterExclude() {}

TYPEDEF_CLASS_SOURCE(CollisionFilterExclude, 0xe54547f0)
TYPEDEF_CLASS_BUILDS(CollisionFilterExclude, CollisionFilterType)

rstl::rc_ptr< ICollisionFilter > CCollisionFilterExclude::BuildFilter() {
  const CCollisionBehaviorList behaviors =
      NCollisionFilterUtils::build_collision_behavior_list(GetData().mCollisionFilterMaterials.mCollisionBehaviors);
  const CCollisionFilterList filters =
      NCollisionFilterUtils::build_collision_filter_list(GetData().mCollisionFilterMaterials.mCollisionFilters);
  return rstl::make_ncrc_ptr< CExcludeCollisionFilter >(behaviors, filters);
}
