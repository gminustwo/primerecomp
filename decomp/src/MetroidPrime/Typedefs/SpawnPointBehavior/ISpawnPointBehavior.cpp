#include "MetroidPrime/Typedefs/SpawnPointBehavior/ISpawnPointBehavior.hpp"

ISpawnPointBehavior::ISpawnPointBehavior(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

ISpawnPointBehavior::~ISpawnPointBehavior() {}

TYPEDEF_INTERFACE_SOURCE(SpawnPointBehavior)
