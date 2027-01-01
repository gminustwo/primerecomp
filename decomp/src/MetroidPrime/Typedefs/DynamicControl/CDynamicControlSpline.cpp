#include "MetroidPrime/Typedefs/DynamicControl/CDynamicControlSpline.hpp"

#include "MetroidPrime/NDynamicControlHelper.hpp"

static rstl::rc_ptr< IDynamicControl > Build(const rstl::rc_ptr< STypedefInterfaceProperties >& properties) {
  const rstl::auto_ptr< IDynamicControl > control =
      IDynamicControl::BuildFromScriptData(reinterpret_cast< const rstl::rc_ptr< SLdrIDynamicControl >& >(properties));
  return control.owns() ? rstl::rc_ptr< IDynamicControl >(control.release()) : rstl::rc_ptr< IDynamicControl >();
}

CDynamicControlSpline::CDynamicControlSpline(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IDynamicControl(properties), mControl(Build(GetData().mControl)) {}

CDynamicControlSpline::~CDynamicControlSpline() {}

TYPEDEF_CLASS_SOURCE(DynamicControlSpline, 0xbfe5b7e2)
TYPEDEF_CLASS_BUILDS(DynamicControlSpline, DynamicControl)

float CDynamicControlSpline::GetAnalogInput(const CFinalInput& input) const {
  return GetData().mSpline.EvaluateAt(NDynamicControlHelper::GetAnalogInput(mControl, input), nullptr);
}

float CDynamicControlSpline::GetPreviousAnalogInput(const CFinalInput& input) const {
  return GetData().mSpline.EvaluateAt(NDynamicControlHelper::GetPreviousAnalogInput(mControl, input), nullptr);
}

bool CDynamicControlSpline::GetDigitalHeldInput(const CFinalInput& input) const {
  return NDynamicControlHelper::GetDigitalHeldInput(mControl, input);
}

bool CDynamicControlSpline::GetDigitalPressedInput(const CFinalInput& input) const {
  return NDynamicControlHelper::GetDigitalPressedInput(mControl, input);
}

bool CDynamicControlSpline::GetDigitalReleasedInput(const CFinalInput& input) const {
  return NDynamicControlHelper::GetDigitalReleasedInput(mControl, input);
}

IDynamicControl::EDigitalInput CDynamicControlSpline::GetDigitalInput(const CFinalInput& input) const {
  return NDynamicControlHelper::GetDigitalInput(mControl, input);
}

CDynamicControlSpline::CDynamicControlSpline(const rstl::rc_ptr< STypedefInterfaceProperties >& properties,
                                             const rstl::rc_ptr< IDynamicControl >& control)
: IDynamicControl(properties), mControl(control) {}
