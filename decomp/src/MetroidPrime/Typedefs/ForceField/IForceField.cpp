#include "MetroidPrime/Typedefs/ForceField/IForceField.hpp"

IForceField::IForceField(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

IForceField::~IForceField() {}

TYPEDEF_INTERFACE_SOURCE(ForceField)
