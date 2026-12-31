#include "MetroidPrime/Typedefs/DynamicControl/IDynamicControl.hpp"

IDynamicControl::IDynamicControl(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

IDynamicControl::~IDynamicControl() {}

TYPEDEF_INTERFACE_SOURCE(DynamicControl)
