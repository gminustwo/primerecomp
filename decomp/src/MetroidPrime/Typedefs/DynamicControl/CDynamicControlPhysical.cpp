#include "MetroidPrime/Typedefs/DynamicControl/CDynamicControlPhysical.hpp"

#include "Kyoto/Input/CFinalInput.hpp"

CDynamicControlPhysical::CDynamicControlPhysical(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IDynamicControl(properties) {}

CDynamicControlPhysical::~CDynamicControlPhysical() {}

TYPEDEF_CLASS_SOURCE(DynamicControlPhysical, 0x878ab37c)
TYPEDEF_CLASS_BUILDS(DynamicControlPhysical, DynamicControl)

float CDynamicControlPhysical::GetAnalogInput(const CFinalInput& input) const {
  return input.GetAnalog(EControl(GetData().mPhysicalControlEnum));
}

float CDynamicControlPhysical::GetPreviousAnalogInput(const CFinalInput& input) const {
  return input.GetPreviousAnalog(EControl(GetData().mPhysicalControlEnum));
}

bool CDynamicControlPhysical::GetDigitalHeldInput(const CFinalInput& input) const {
  return input.GetDigitalHeld(EControl(GetData().mPhysicalControlEnum));
}

bool CDynamicControlPhysical::GetDigitalPressedInput(const CFinalInput& input) const {
  return input.GetDigitalPressed(EControl(GetData().mPhysicalControlEnum));
}

bool CDynamicControlPhysical::GetDigitalReleasedInput(const CFinalInput& input) const {
  return input.GetDigitalReleased(EControl(GetData().mPhysicalControlEnum));
}

IDynamicControl::EDigitalInput CDynamicControlPhysical::GetDigitalInput(const CFinalInput& input) const {
  if (input.GetDigitalHeld(EControl(GetData().mPhysicalControlEnum))) {
    return input.GetDigitalPressed(EControl(GetData().mPhysicalControlEnum)) ? kDI_Pressed : kDI_Held;
  }
  return input.GetDigitalReleased(EControl(GetData().mPhysicalControlEnum)) ? kDI_Released : kDI_None;
}
