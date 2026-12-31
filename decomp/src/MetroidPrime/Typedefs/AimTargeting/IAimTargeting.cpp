#include "MetroidPrime/Typedefs/AimTargeting/IAimTargeting.hpp"

IAimTargeting::IAimTargeting(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

IAimTargeting::~IAimTargeting() {}

TYPEDEF_INTERFACE_SOURCE(AimTargeting)
