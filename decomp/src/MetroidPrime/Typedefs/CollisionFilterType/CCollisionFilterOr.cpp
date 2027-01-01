#include "MetroidPrime/Typedefs/CollisionFilterType/CCollisionFilterOr.hpp"

#include "Collision/COrCollisionFilter.hpp"
#include "Collision/CPassAllCollisionFilter.hpp"
#include "rstl/ncrc_ptr.hpp"

static rstl::rc_ptr< ICollisionFilter > BuildPart(const rstl::rc_ptr< STypedefInterfaceProperties >& properties) {
  const rstl::rc_ptr< SLdrICollisionFilterType >& data =
      reinterpret_cast< const rstl::rc_ptr< SLdrICollisionFilterType >& >(properties);
  if (data) {
    return ICollisionFilterType::BuildFromScriptData(data)->BuildFilter();
  }
  return rstl::rc_ptr< ICollisionFilter >(NEW CPassAllCollisionFilter);
}

CCollisionFilterOr::CCollisionFilterOr(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICollisionFilterType(properties) {}

CCollisionFilterOr::~CCollisionFilterOr() {}

TYPEDEF_CLASS_SOURCE(CollisionFilterOr, 0xccedcef1)
TYPEDEF_CLASS_BUILDS(CollisionFilterOr, CollisionFilterType)

rstl::rc_ptr< ICollisionFilter > CCollisionFilterOr::BuildFilter() {
  const rstl::rc_ptr< ICollisionFilter > first = BuildPart(GetData().mFirst);
  const rstl::rc_ptr< ICollisionFilter > second = BuildPart(GetData().mSecond);
  return rstl::make_ncrc_ptr< COrCollisionFilter >(first, second);
}
