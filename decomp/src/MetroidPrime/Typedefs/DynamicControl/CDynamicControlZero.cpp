#include "MetroidPrime/Typedefs/DynamicControl/CDynamicControlZero.hpp"

CDynamicControlZero::CDynamicControlZero(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IDynamicControl(properties) {}

CDynamicControlZero::~CDynamicControlZero() {}

TYPEDEF_CLASS_SOURCE(DynamicControlZero, 0xb54e6375)
TYPEDEF_CLASS_BUILDS(DynamicControlZero, DynamicControl)

float CDynamicControlZero::GetAnalogInput(const CFinalInput& input) const { return 0.f; }

float CDynamicControlZero::GetPreviousAnalogInput(const CFinalInput& input) const { return 0.f; }

bool CDynamicControlZero::GetDigitalHeldInput(const CFinalInput& input) const { return false; }

bool CDynamicControlZero::GetDigitalPressedInput(const CFinalInput& input) const { return false; }

bool CDynamicControlZero::GetDigitalReleasedInput(const CFinalInput& input) const { return false; }

IDynamicControl::EDigitalInput CDynamicControlZero::GetDigitalInput(const CFinalInput& input) const { return kDI_None; }
