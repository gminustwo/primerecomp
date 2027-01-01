#include "MetroidPrime/Typedefs/ProjectileInaccuracy/IProjectileInaccuracy.hpp"

IProjectileInaccuracy::IProjectileInaccuracy(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

IProjectileInaccuracy::~IProjectileInaccuracy() {}

TYPEDEF_INTERFACE_SOURCE(ProjectileInaccuracy)
