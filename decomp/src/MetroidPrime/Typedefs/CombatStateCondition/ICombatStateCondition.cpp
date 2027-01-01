#include "MetroidPrime/Typedefs/CombatStateCondition/ICombatStateCondition.hpp"

ICombatStateCondition::ICombatStateCondition(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

ICombatStateCondition::~ICombatStateCondition() {}

TYPEDEF_INTERFACE_SOURCE(CombatStateCondition)
