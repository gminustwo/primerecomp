#include "MetroidPrime/Typedefs/CreatureAction/ICreatureAction.hpp"

ICreatureAction::ICreatureAction(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

ICreatureAction::~ICreatureAction() {}

TYPEDEF_INTERFACE_SOURCE(CreatureAction)

ETypedefInterfaceType ICreatureAction::GetType() const { return GetTypedefInterfaceType(); }
