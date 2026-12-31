#include "MetroidPrime/Typedefs/DynamicControl/CDynamicControlMultiply.hpp"

#include "MetroidPrime/NDynamicControlHelper.hpp"

static rstl::rc_ptr< IDynamicControl > Build(const rstl::rc_ptr< STypedefInterfaceProperties >& properties) {
  const rstl::auto_ptr< IDynamicControl > control =
      IDynamicControl::BuildFromScriptData(reinterpret_cast< const rstl::rc_ptr< SLdrIDynamicControl >& >(properties));
  return control.owns() ? rstl::rc_ptr< IDynamicControl >(control.release()) : rstl::rc_ptr< IDynamicControl >();
}
static bool IsDown(IDynamicControl::EDigitalInput input) {
  return input == IDynamicControl::kDI_Pressed || input == IDynamicControl::kDI_Held;
}

CDynamicControlMultiply::CDynamicControlMultiply(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IDynamicControl(properties), mFirst(Build(GetData().mFirst)), mSecond(Build(GetData().mSecond)) {}

CDynamicControlMultiply::~CDynamicControlMultiply() {}

TYPEDEF_CLASS_SOURCE(DynamicControlMultiply, 0x6b1222cb)
TYPEDEF_CLASS_BUILDS(DynamicControlMultiply, DynamicControl)

float CDynamicControlMultiply::GetAnalogInput(const CFinalInput& input) const {
  const float first = NDynamicControlHelper::GetAnalogInput(mFirst, input);
  const float second = NDynamicControlHelper::GetAnalogInput(mSecond, input);
  return first * second;
}

float CDynamicControlMultiply::GetPreviousAnalogInput(const CFinalInput& input) const {
  const float first = NDynamicControlHelper::GetPreviousAnalogInput(mFirst, input);
  const float second = NDynamicControlHelper::GetPreviousAnalogInput(mSecond, input);
  return first * second;
}

bool CDynamicControlMultiply::GetDigitalHeldInput(const CFinalInput& input) const {
  const bool heldFirst = NDynamicControlHelper::GetDigitalHeldInput(mFirst, input);
  const bool heldSecond = NDynamicControlHelper::GetDigitalHeldInput(mSecond, input);
  return heldFirst && heldSecond;
}

bool CDynamicControlMultiply::GetDigitalPressedInput(const CFinalInput& input) const {
  const bool heldFirst = NDynamicControlHelper::GetDigitalHeldInput(mFirst, input);
  const bool pressedFirst = NDynamicControlHelper::GetDigitalPressedInput(mFirst, input);
  const bool heldSecond = NDynamicControlHelper::GetDigitalHeldInput(mSecond, input);
  const bool pressedSecond = NDynamicControlHelper::GetDigitalPressedInput(mSecond, input);
  return heldFirst && heldSecond && (pressedFirst || pressedSecond);
}

bool CDynamicControlMultiply::GetDigitalReleasedInput(const CFinalInput& input) const {
  const bool heldFirst = NDynamicControlHelper::GetDigitalHeldInput(mFirst, input);
  const bool pressedFirst = NDynamicControlHelper::GetDigitalPressedInput(mFirst, input);
  const bool releasedFirst = NDynamicControlHelper::GetDigitalReleasedInput(mFirst, input);
  const bool heldSecond = NDynamicControlHelper::GetDigitalHeldInput(mSecond, input);
  const bool pressedSecond = NDynamicControlHelper::GetDigitalPressedInput(mSecond, input);
  const bool releasedSecond = NDynamicControlHelper::GetDigitalReleasedInput(mSecond, input);
  if (releasedSecond && heldFirst && !pressedFirst) {
    return true;
  }
  return (releasedFirst && releasedSecond) || (releasedFirst && heldSecond && !pressedSecond);
}

IDynamicControl::EDigitalInput CDynamicControlMultiply::GetDigitalInput(const CFinalInput& input) const {
  const EDigitalInput first = NDynamicControlHelper::GetDigitalInput(mFirst, input);
  const EDigitalInput second = NDynamicControlHelper::GetDigitalInput(mSecond, input);
  if (IsDown(first) && IsDown(second)) {
    return first == kDI_Pressed || second == kDI_Pressed ? kDI_Pressed : kDI_Held;
  }
  if ((first == kDI_Held && second == kDI_Released) || (first == kDI_Released && second == kDI_Held) ||
      (first == kDI_Released && second == kDI_Released)) {
    return kDI_Released;
  }
  return kDI_None;
}

CDynamicControlMultiply::CDynamicControlMultiply(const rstl::rc_ptr< STypedefInterfaceProperties >& properties,
                                                 const rstl::rc_ptr< IDynamicControl >& first,
                                                 const rstl::rc_ptr< IDynamicControl >& second)
: IDynamicControl(properties), mFirst(first), mSecond(second) {}
