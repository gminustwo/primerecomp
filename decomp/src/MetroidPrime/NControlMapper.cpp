#include "MetroidPrime/NControlMapper.hpp"

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Input/CFinalInput.hpp"
#include "MetroidPrime/CPlayerControls.hpp"

static inline const CPlayerControls& ControlsOf(const CFinalInput& input) {
  return CPlayerControls::GetPlayerControlsForControlScheme(
      CPlayerControls::GetCurrentControlScheme(input.GetControllerIndex()));
}

static inline const IDynamicControl* ControlOf(const CDataEnumValue& command, const CFinalInput& input) {
  return ControlsOf(input).GetDynamicControl(command).get();
}

namespace NControlMapper {
void GetCommandInput(rstl::vector< CDataEnumValue >::const_iterator command, const CFinalInput& input,
                     SCommandInput& result) {
  const rstl::rc_ptr< IDynamicControl >& control = ControlsOf(input).GetDynamicControl(command);
  if (control) {
    result.mAnalog = control->GetAnalogInput(input);
    result.mPreviousAnalog = control->GetPreviousAnalogInput(input);
    result.mDigital = control->GetDigitalInput(input);
  } else {
    result.mAnalog = 0.f;
    result.mPreviousAnalog = 0.f;
    result.mDigital = IDynamicControl::kDI_None;
  }
}

float GetAnalogInput(const CDataEnumValue& command, const CFinalInput& input) {
  const IDynamicControl* const control = ControlOf(command, input);
  return control != nullptr ? control->GetAnalogInput(input) : 0.f;
}

float GetAnalogInput(NControlCommands::ECommand command, const CFinalInput& input) {
  return GetAnalogInput(NControlCommands::GetDataEnumValueForCommand(command), input);
}

float GetPreviousAnalogInput(const CDataEnumValue& command, const CFinalInput& input) {
  const IDynamicControl* const control = ControlOf(command, input);
  return control != nullptr ? control->GetPreviousAnalogInput(input) : 0.f;
}

bool GetDigitalHeldInput(const CDataEnumValue& command, const CFinalInput& input) {
  const IDynamicControl* const control = ControlOf(command, input);
  return control != nullptr && control->GetDigitalHeldInput(input);
}

bool GetDigitalHeldInput(NControlCommands::ECommand command, const CFinalInput& input) {
  return GetDigitalHeldInput(NControlCommands::GetDataEnumValueForCommand(command), input);
}

bool GetDigitalPressedInput(const CDataEnumValue& command, const CFinalInput& input) {
  const IDynamicControl* const control = ControlOf(command, input);
  return control != nullptr && control->GetDigitalPressedInput(input);
}

bool GetDigitalPressedInput(NControlCommands::ECommand command, const CFinalInput& input) {
  return GetDigitalPressedInput(NControlCommands::GetDataEnumValueForCommand(command), input);
}

bool GetDigitalReleasedInput(const CDataEnumValue& command, const CFinalInput& input) {
  const IDynamicControl* const control = ControlOf(command, input);
  return control != nullptr && control->GetDigitalReleasedInput(input);
}

bool GetDigitalReleasedInput(NControlCommands::ECommand command, const CFinalInput& input) {
  return GetDigitalReleasedInput(NControlCommands::GetDataEnumValueForCommand(command), input);
}

IDynamicControl::EDigitalInput GetDigitalInput(const CDataEnumValue& command, const CFinalInput& input) {
  const IDynamicControl* const control = ControlOf(command, input);
  return control != nullptr ? control->GetDigitalInput(input) : IDynamicControl::kDI_None;
}

uint GetDefinedCommandCount(const CFinalInput& input) { return uint(ControlsOf(input).GetCommands().size()); }

const rstl::vector< CDataEnumValue >& GetDefinedCommands(const CFinalInput& input) {
  return ControlsOf(input).GetCommands();
}

const CMayaSpline& GetControlSpline(const CFinalInput& input, NControlCommands::EControlSpline spline) {
  return ControlsOf(input).GetControlSpline(spline);
}

const rstl::ncrc_ptr< rstl::vector< CObjectId > >& GetCommandImageVector(const CFinalInput& input) {
  return ControlsOf(input).GetCommandImageVector();
}

CObjectId GetCommandIcon(const CDataEnumValue& command, const CFinalInput& input) {
  const CObjectId* const image = ControlsOf(input).GetCommandImage(command);
  return image != nullptr ? *image : CObjectId::Invalid();
}
} // namespace NControlMapper
