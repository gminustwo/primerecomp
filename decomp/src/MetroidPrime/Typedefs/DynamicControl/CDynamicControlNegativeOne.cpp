#include "MetroidPrime/Typedefs/DynamicControl/CDynamicControlNegativeOne.hpp"

CDynamicControlNegativeOne::CDynamicControlNegativeOne(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IDynamicControl(properties) {}

CDynamicControlNegativeOne::~CDynamicControlNegativeOne() {}

TYPEDEF_CLASS_SOURCE(DynamicControlNegativeOne, 0xb112749b)
TYPEDEF_CLASS_BUILDS(DynamicControlNegativeOne, DynamicControl)

float CDynamicControlNegativeOne::GetAnalogInput(const CFinalInput& input) const { return -1.0f; }

float CDynamicControlNegativeOne::GetPreviousAnalogInput(const CFinalInput& input) const { return -1.0f; }

bool CDynamicControlNegativeOne::GetDigitalHeldInput(const CFinalInput& input) const { return true; }

bool CDynamicControlNegativeOne::GetDigitalPressedInput(const CFinalInput& input) const { return false; }

bool CDynamicControlNegativeOne::GetDigitalReleasedInput(const CFinalInput& input) const { return false; }

IDynamicControl::EDigitalInput CDynamicControlNegativeOne::GetDigitalInput(const CFinalInput& input) const {
  return kDI_Held;
}
