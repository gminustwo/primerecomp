#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"

ICreatureCondition::ICreatureCondition(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

ICreatureCondition::~ICreatureCondition() {}

TYPEDEF_INTERFACE_SOURCE(CreatureCondition)
