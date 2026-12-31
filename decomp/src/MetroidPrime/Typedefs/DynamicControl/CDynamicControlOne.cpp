#include "MetroidPrime/Typedefs/DynamicControl/CDynamicControlOne.hpp"

CDynamicControlOne::CDynamicControlOne(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IDynamicControl(properties) {}

CDynamicControlOne::~CDynamicControlOne() {}

TYPEDEF_CLASS_SOURCE(DynamicControlOne, 0x26e891cb)
TYPEDEF_CLASS_BUILDS(DynamicControlOne, DynamicControl)

float CDynamicControlOne::GetAnalogInput(const CFinalInput& input) const { return 1.0f; }

float CDynamicControlOne::GetPreviousAnalogInput(const CFinalInput& input) const { return 1.0f; }

bool CDynamicControlOne::GetDigitalHeldInput(const CFinalInput& input) const { return true; }

bool CDynamicControlOne::GetDigitalPressedInput(const CFinalInput& input) const { return false; }

bool CDynamicControlOne::GetDigitalReleasedInput(const CFinalInput& input) const { return false; }

IDynamicControl::EDigitalInput CDynamicControlOne::GetDigitalInput(const CFinalInput& input) const { return kDI_Held; }
