#include "MetroidPrime/Typedefs/ActorPhysicsPrimitive/IActorPhysicsPrimitive.hpp"

IActorPhysicsPrimitive::IActorPhysicsPrimitive(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IPhysicsPrimitive(properties) {}

IActorPhysicsPrimitive::~IActorPhysicsPrimitive() {}

TYPEDEF_INTERFACE_SOURCE(ActorPhysicsPrimitive)
