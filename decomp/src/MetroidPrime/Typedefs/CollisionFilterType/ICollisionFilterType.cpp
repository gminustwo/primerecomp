#include "MetroidPrime/Typedefs/CollisionFilterType/ICollisionFilterType.hpp"

ICollisionFilterType::ICollisionFilterType(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

ICollisionFilterType::~ICollisionFilterType() {}

TYPEDEF_INTERFACE_SOURCE(CollisionFilterType)
