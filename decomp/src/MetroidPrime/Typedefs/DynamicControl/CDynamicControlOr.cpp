#include "MetroidPrime/Typedefs/DynamicControl/CDynamicControlOr.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/NDynamicControlHelper.hpp"

static rstl::rc_ptr< IDynamicControl > Build(const rstl::rc_ptr< STypedefInterfaceProperties >& properties) {
  const rstl::auto_ptr< IDynamicControl > control =
      IDynamicControl::BuildFromScriptData(reinterpret_cast< const rstl::rc_ptr< SLdrIDynamicControl >& >(properties));
  return control.owns() ? rstl::rc_ptr< IDynamicControl >(control.release()) : rstl::rc_ptr< IDynamicControl >();
}
static bool IsDown(IDynamicControl::EDigitalInput input) {
  return input == IDynamicControl::kDI_Pressed || input == IDynamicControl::kDI_Held;
}

CDynamicControlOr::CDynamicControlOr(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IDynamicControl(properties), mFirst(Build(GetData().mFirst)), mSecond(Build(GetData().mSecond)) {}

CDynamicControlOr::~CDynamicControlOr() {}

TYPEDEF_CLASS_SOURCE(DynamicControlOr, 0x14b1379f)
TYPEDEF_CLASS_BUILDS(DynamicControlOr, DynamicControl)

float CDynamicControlOr::GetAnalogInput(const CFinalInput& input) const {
  const float first = NDynamicControlHelper::GetAnalogInput(mFirst, input);
  const float second = NDynamicControlHelper::GetAnalogInput(mSecond, input);
  return CMath::FastMax(first, second);
}

float CDynamicControlOr::GetPreviousAnalogInput(const CFinalInput& input) const {
  const float first = NDynamicControlHelper::GetPreviousAnalogInput(mFirst, input);
  const float second = NDynamicControlHelper::GetPreviousAnalogInput(mSecond, input);
  return CMath::FastMax(first, second);
}

bool CDynamicControlOr::GetDigitalHeldInput(const CFinalInput& input) const {
  const bool heldFirst = NDynamicControlHelper::GetDigitalHeldInput(mFirst, input);
  const bool heldSecond = NDynamicControlHelper::GetDigitalHeldInput(mSecond, input);
  return heldFirst || heldSecond;
}

bool CDynamicControlOr::GetDigitalPressedInput(const CFinalInput& input) const {
  const bool heldFirst = NDynamicControlHelper::GetDigitalHeldInput(mFirst, input);
  const bool pressedFirst = NDynamicControlHelper::GetDigitalPressedInput(mFirst, input);
  const bool releasedFirst = NDynamicControlHelper::GetDigitalReleasedInput(mFirst, input);
  const bool heldSecond = NDynamicControlHelper::GetDigitalHeldInput(mSecond, input);
  const bool pressedSecond = NDynamicControlHelper::GetDigitalPressedInput(mSecond, input);
  const bool releasedSecond = NDynamicControlHelper::GetDigitalReleasedInput(mSecond, input);
  if (pressedFirst && !heldSecond && !releasedSecond) {
    return true;
  }
  return (pressedFirst && pressedSecond) || (pressedSecond && !heldFirst && !releasedFirst);
}

bool CDynamicControlOr::GetDigitalReleasedInput(const CFinalInput& input) const {
  const bool heldFirst = NDynamicControlHelper::GetDigitalHeldInput(mFirst, input);
  const bool releasedFirst = NDynamicControlHelper::GetDigitalReleasedInput(mFirst, input);
  const bool heldSecond = NDynamicControlHelper::GetDigitalHeldInput(mSecond, input);
  const bool releasedSecond = NDynamicControlHelper::GetDigitalReleasedInput(mSecond, input);
  return !heldFirst && !heldSecond && (releasedFirst || releasedSecond);
}

IDynamicControl::EDigitalInput CDynamicControlOr::GetDigitalInput(const CFinalInput& input) const {
  const EDigitalInput first = NDynamicControlHelper::GetDigitalInput(mFirst, input);
  const EDigitalInput second = NDynamicControlHelper::GetDigitalInput(mSecond, input);
  if (IsDown(first) || IsDown(second)) {
    if ((first == kDI_Pressed && second == kDI_None) || (first == kDI_None && second == kDI_Pressed) ||
        (first == kDI_Pressed && second == kDI_Pressed)) {
      return kDI_Pressed;
    }
    return kDI_Held;
  }
  return first == kDI_Released || second == kDI_Released ? kDI_Released : kDI_None;
}

CDynamicControlOr::CDynamicControlOr(const rstl::rc_ptr< STypedefInterfaceProperties >& properties,
                                     const rstl::rc_ptr< IDynamicControl >& first,
                                     const rstl::rc_ptr< IDynamicControl >& second)
: IDynamicControl(properties), mFirst(first), mSecond(second) {}
