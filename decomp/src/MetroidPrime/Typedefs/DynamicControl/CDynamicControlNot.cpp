#include "MetroidPrime/Typedefs/DynamicControl/CDynamicControlNot.hpp"

#include "MetroidPrime/NDynamicControlHelper.hpp"

static rstl::rc_ptr< IDynamicControl > Build(const rstl::rc_ptr< STypedefInterfaceProperties >& properties) {
  const rstl::auto_ptr< IDynamicControl > control =
      IDynamicControl::BuildFromScriptData(reinterpret_cast< const rstl::rc_ptr< SLdrIDynamicControl >& >(properties));
  return control.owns() ? rstl::rc_ptr< IDynamicControl >(control.release()) : rstl::rc_ptr< IDynamicControl >();
}

CDynamicControlNot::CDynamicControlNot(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IDynamicControl(properties), mControl(Build(GetData().mControl)) {}

CDynamicControlNot::~CDynamicControlNot() {}

TYPEDEF_CLASS_SOURCE(DynamicControlNot, 0xb1d4f567)
TYPEDEF_CLASS_BUILDS(DynamicControlNot, DynamicControl)

float CDynamicControlNot::GetAnalogInput(const CFinalInput& input) const {
  return __builtin_fabsf(NDynamicControlHelper::GetAnalogInput(mControl, input)) < 0.00001f ? 1.f : 0.f;
}

float CDynamicControlNot::GetPreviousAnalogInput(const CFinalInput& input) const {
  return __builtin_fabsf(NDynamicControlHelper::GetPreviousAnalogInput(mControl, input)) < 0.00001f ? 1.f : 0.f;
}

bool CDynamicControlNot::GetDigitalHeldInput(const CFinalInput& input) const {
  return !NDynamicControlHelper::GetDigitalHeldInput(mControl, input);
}

bool CDynamicControlNot::GetDigitalPressedInput(const CFinalInput& input) const {
  return NDynamicControlHelper::GetDigitalReleasedInput(mControl, input);
}

bool CDynamicControlNot::GetDigitalReleasedInput(const CFinalInput& input) const {
  return NDynamicControlHelper::GetDigitalPressedInput(mControl, input);
}

IDynamicControl::EDigitalInput CDynamicControlNot::GetDigitalInput(const CFinalInput& input) const {
  switch (NDynamicControlHelper::GetDigitalInput(mControl, input)) {
  case kDI_None:
    return kDI_Held;
  case kDI_Pressed:
    return kDI_Released;
  case kDI_Released:
    return kDI_Pressed;
  case kDI_Held:
    return kDI_None;
  default:
    return EDigitalInput(-1);
  }
}

CDynamicControlNot::CDynamicControlNot(const rstl::rc_ptr< STypedefInterfaceProperties >& properties,
                                       const rstl::rc_ptr< IDynamicControl >& control)
: IDynamicControl(properties), mControl(control) {}
