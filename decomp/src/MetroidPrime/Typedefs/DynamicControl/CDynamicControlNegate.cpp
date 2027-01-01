#include "MetroidPrime/Typedefs/DynamicControl/CDynamicControlNegate.hpp"

#include "MetroidPrime/NDynamicControlHelper.hpp"

static rstl::rc_ptr< IDynamicControl > Build(const rstl::rc_ptr< STypedefInterfaceProperties >& properties) {
  const rstl::auto_ptr< IDynamicControl > control =
      IDynamicControl::BuildFromScriptData(reinterpret_cast< const rstl::rc_ptr< SLdrIDynamicControl >& >(properties));
  return control.owns() ? rstl::rc_ptr< IDynamicControl >(control.release()) : rstl::rc_ptr< IDynamicControl >();
}

CDynamicControlNegate::CDynamicControlNegate(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IDynamicControl(properties), mControl(Build(GetData().mControl)) {}

CDynamicControlNegate::~CDynamicControlNegate() {}

TYPEDEF_CLASS_SOURCE(DynamicControlNegate, 0xb0ccf480)
TYPEDEF_CLASS_BUILDS(DynamicControlNegate, DynamicControl)

float CDynamicControlNegate::GetAnalogInput(const CFinalInput& input) const {
  return -NDynamicControlHelper::GetAnalogInput(mControl, input);
}

float CDynamicControlNegate::GetPreviousAnalogInput(const CFinalInput& input) const {
  return -NDynamicControlHelper::GetPreviousAnalogInput(mControl, input);
}

bool CDynamicControlNegate::GetDigitalHeldInput(const CFinalInput& input) const {
  return NDynamicControlHelper::GetDigitalHeldInput(mControl, input);
}

bool CDynamicControlNegate::GetDigitalPressedInput(const CFinalInput& input) const {
  return NDynamicControlHelper::GetDigitalPressedInput(mControl, input);
}

bool CDynamicControlNegate::GetDigitalReleasedInput(const CFinalInput& input) const {
  return NDynamicControlHelper::GetDigitalReleasedInput(mControl, input);
}

IDynamicControl::EDigitalInput CDynamicControlNegate::GetDigitalInput(const CFinalInput& input) const {
  return NDynamicControlHelper::GetDigitalInput(mControl, input);
}

CDynamicControlNegate::CDynamicControlNegate(const rstl::rc_ptr< STypedefInterfaceProperties >& properties,
                                             const rstl::rc_ptr< IDynamicControl >& control)
: IDynamicControl(properties), mControl(control) {}
