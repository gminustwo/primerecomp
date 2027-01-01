#include "MetroidPrime/Typedefs/CollisionFilterType/CCollisionFilterAnd.hpp"

#include "Collision/CAndCollisionFilter.hpp"
#include "Collision/CPassAllCollisionFilter.hpp"
#include "rstl/ncrc_ptr.hpp"

static rstl::rc_ptr< ICollisionFilter > BuildPart(const rstl::rc_ptr< STypedefInterfaceProperties >& properties) {
  const rstl::rc_ptr< SLdrICollisionFilterType >& data =
      reinterpret_cast< const rstl::rc_ptr< SLdrICollisionFilterType >& >(properties);
  if (data) {
    return ICollisionFilterType::BuildFromScriptData(data)->BuildFilter();
  }
  return rstl::make_ncrc_ptr< CPassAllCollisionFilter >();
}

CCollisionFilterAnd::CCollisionFilterAnd(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICollisionFilterType(properties) {}

CCollisionFilterAnd::~CCollisionFilterAnd() {}

TYPEDEF_CLASS_SOURCE(CollisionFilterAnd, 0x12a0b563)
TYPEDEF_CLASS_BUILDS(CollisionFilterAnd, CollisionFilterType)

rstl::rc_ptr< ICollisionFilter > CCollisionFilterAnd::BuildFilter() {
  const rstl::rc_ptr< ICollisionFilter > first = BuildPart(GetData().mFirst);
  const rstl::rc_ptr< ICollisionFilter > second = BuildPart(GetData().mSecond);
  return rstl::make_ncrc_ptr< CAndCollisionFilter >(first, second);
}
