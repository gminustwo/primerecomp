#include "MetroidPrime/Typedefs/CreatureNavigationLogic/ICreatureNavigationLogic.hpp"

ICreatureNavigationLogic::ICreatureNavigationLogic(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

ICreatureNavigationLogic::~ICreatureNavigationLogic() {}

TYPEDEF_INTERFACE_SOURCE(CreatureNavigationLogic)
