#include "MetroidPrime/Typedefs/CreatureActionSelector/ICreatureActionSelector.hpp"

ICreatureActionSelector::ICreatureActionSelector(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

ICreatureActionSelector::~ICreatureActionSelector() {}

TYPEDEF_INTERFACE_SOURCE(CreatureActionSelector)
