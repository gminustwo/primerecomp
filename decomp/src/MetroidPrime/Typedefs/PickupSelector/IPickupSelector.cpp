#include "MetroidPrime/Typedefs/PickupSelector/IPickupSelector.hpp"

IPickupSelector::IPickupSelector(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

IPickupSelector::~IPickupSelector() {}

TYPEDEF_INTERFACE_SOURCE(PickupSelector)
