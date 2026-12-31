#include "MetroidPrime/Typedefs/InventoryValues/IInventoryValues.hpp"

IInventoryValues::IInventoryValues(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

IInventoryValues::~IInventoryValues() {}

TYPEDEF_INTERFACE_SOURCE(InventoryValues)
