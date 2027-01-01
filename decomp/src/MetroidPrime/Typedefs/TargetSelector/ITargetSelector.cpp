#include "MetroidPrime/Typedefs/TargetSelector/ITargetSelector.hpp"

ITargetSelector::ITargetSelector(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

ITargetSelector::~ITargetSelector() {}

TYPEDEF_INTERFACE_SOURCE(TargetSelector)
