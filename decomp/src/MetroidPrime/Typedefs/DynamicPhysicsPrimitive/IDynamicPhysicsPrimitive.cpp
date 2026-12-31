#include "MetroidPrime/Typedefs/DynamicPhysicsPrimitive/IDynamicPhysicsPrimitive.hpp"

IDynamicPhysicsPrimitive::IDynamicPhysicsPrimitive(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IPhysicsPrimitive(properties) {}

IDynamicPhysicsPrimitive::~IDynamicPhysicsPrimitive() {}

TYPEDEF_INTERFACE_SOURCE(DynamicPhysicsPrimitive)
