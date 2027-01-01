#include "MetroidPrime/Typedefs/DynamicControl/CDynamicControlScriptedReal.hpp"

#include "MetroidPrime/CPlayerControls.hpp"

CDynamicControlScriptedReal::CDynamicControlScriptedReal(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IDynamicControl(properties) {}

CDynamicControlScriptedReal::~CDynamicControlScriptedReal() {}

TYPEDEF_CLASS_SOURCE(DynamicControlScriptedReal, 0xce80aaf5)
TYPEDEF_CLASS_BUILDS(DynamicControlScriptedReal, DynamicControl)

float CDynamicControlScriptedReal::GetAnalogInput(const CFinalInput& input) const { return GetValue(); }

float CDynamicControlScriptedReal::GetPreviousAnalogInput(const CFinalInput& input) const {
  return CPlayerControls::GetPreviousScriptedRealForId(GetData().mScriptedReal);
}

bool CDynamicControlScriptedReal::GetDigitalHeldInput(const CFinalInput& input) const {
  return !(__builtin_fabsf(GetValue()) < 0.00001f);
}

bool CDynamicControlScriptedReal::GetDigitalPressedInput(const CFinalInput& input) const { return false; }

bool CDynamicControlScriptedReal::GetDigitalReleasedInput(const CFinalInput& input) const { return false; }

IDynamicControl::EDigitalInput CDynamicControlScriptedReal::GetDigitalInput(const CFinalInput& input) const {
  return !(__builtin_fabsf(GetValue()) < 0.00001f) ? kDI_Held : kDI_None;
}

float CDynamicControlScriptedReal::GetValue() const {
  return CPlayerControls::GetScriptedRealForId(GetData().mScriptedReal);
}
