#include "MetroidPrime/Typedefs/InventoryValue/IInventoryValue.hpp"

IInventoryValue::IInventoryValue(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

IInventoryValue::~IInventoryValue() {}

TYPEDEF_INTERFACE_SOURCE(InventoryValue)
