#include "MetroidPrime/Typedefs/OrbitPositionControl/IOrbitPositionControl.hpp"

IOrbitPositionControl::IOrbitPositionControl(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

IOrbitPositionControl::~IOrbitPositionControl() {}

TYPEDEF_INTERFACE_SOURCE(OrbitPositionControl)

void IOrbitPositionControl::OverrideOrbitPosition(const CAnimUserNotify& notify) {}

void IOrbitPositionControl::RevertOrbitPosition() {}
