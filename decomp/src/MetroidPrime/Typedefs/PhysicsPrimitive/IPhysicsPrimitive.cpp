#include "MetroidPrime/Typedefs/PhysicsPrimitive/IPhysicsPrimitive.hpp"

IPhysicsPrimitive::IPhysicsPrimitive(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

IPhysicsPrimitive::~IPhysicsPrimitive() {}

TYPEDEF_INTERFACE_SOURCE(PhysicsPrimitive)
