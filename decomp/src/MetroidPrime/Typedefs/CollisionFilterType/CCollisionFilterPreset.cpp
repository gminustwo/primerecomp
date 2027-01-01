#include "MetroidPrime/Typedefs/CollisionFilterType/CCollisionFilterPreset.hpp"

#include "Collision/CIncludeCollisionFilter.hpp"
#include "Collision/CPassAllCollisionFilter.hpp"
#include "rstl/ncrc_ptr.hpp"

CCollisionFilterPreset::CCollisionFilterPreset(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICollisionFilterType(properties) {}

CCollisionFilterPreset::~CCollisionFilterPreset() {}

TYPEDEF_CLASS_SOURCE(CollisionFilterPreset, 0x4fa1b01d)
TYPEDEF_CLASS_BUILDS(CollisionFilterPreset, CollisionFilterType)

rstl::rc_ptr< ICollisionFilter > CCollisionFilterPreset::BuildFilter() {
  switch (int(GetData().mPresetCollisionFilter)) {
  case 0:
    return rstl::make_ncrc_ptr< CIncludeCollisionFilter >(CCollisionFilterList(0x10000));
  case 1:
    return rstl::make_ncrc_ptr< CIncludeCollisionFilter >(CCollisionFilterList(0x8000));
  case 2:
    return rstl::make_ncrc_ptr< CIncludeCollisionFilter >(CCollisionFilterList(0x2000));
  case 3:
    return rstl::make_ncrc_ptr< CIncludeCollisionFilter >(CCollisionFilterList(0x4000));
  case 4:
    return rstl::make_ncrc_ptr< CIncludeCollisionFilter >(CCollisionFilterList(0x4));
  case 5:
    return rstl::make_ncrc_ptr< CIncludeCollisionFilter >(CCollisionFilterList(0x1));
  default:
    return rstl::make_ncrc_ptr< CPassAllCollisionFilter >();
  }
}
