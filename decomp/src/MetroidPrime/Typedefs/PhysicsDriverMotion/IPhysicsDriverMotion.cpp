#include "MetroidPrime/Typedefs/PhysicsDriverMotion/IPhysicsDriverMotion.hpp"

IPhysicsDriverMotion::IPhysicsDriverMotion(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

IPhysicsDriverMotion::~IPhysicsDriverMotion() {}

TYPEDEF_INTERFACE_SOURCE(PhysicsDriverMotion)
