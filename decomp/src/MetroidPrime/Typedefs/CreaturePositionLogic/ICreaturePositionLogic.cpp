#include "MetroidPrime/Typedefs/CreaturePositionLogic/ICreaturePositionLogic.hpp"

ICreaturePositionLogic::ICreaturePositionLogic(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

ICreaturePositionLogic::~ICreaturePositionLogic() {}

TYPEDEF_INTERFACE_SOURCE(CreaturePositionLogic)
