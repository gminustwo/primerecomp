#pragma once

#include "MetroidPrime/Typedefs/DynamicControl/IDynamicControl.hpp"
#include "rstl/rc_ptr.hpp"

// The same as the control's functions, and nothing without a control.
namespace NDynamicControlHelper {
float GetAnalogInput(const rstl::rc_ptr< IDynamicControl >& control, const CFinalInput& input);
float GetPreviousAnalogInput(const rstl::rc_ptr< IDynamicControl >& control, const CFinalInput& input);
bool GetDigitalHeldInput(const rstl::rc_ptr< IDynamicControl >& control, const CFinalInput& input);
bool GetDigitalPressedInput(const rstl::rc_ptr< IDynamicControl >& control, const CFinalInput& input);
bool GetDigitalReleasedInput(const rstl::rc_ptr< IDynamicControl >& control, const CFinalInput& input);
IDynamicControl::EDigitalInput GetDigitalInput(const rstl::rc_ptr< IDynamicControl >& control,
                                               const CFinalInput& input);
} // namespace NDynamicControlHelper
