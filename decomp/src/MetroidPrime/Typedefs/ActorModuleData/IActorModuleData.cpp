#include "MetroidPrime/Typedefs/ActorModuleData/IActorModuleData.hpp"

IActorModuleData::IActorModuleData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

IActorModuleData::~IActorModuleData() {}

TYPEDEF_INTERFACE_SOURCE(ActorModuleData)
