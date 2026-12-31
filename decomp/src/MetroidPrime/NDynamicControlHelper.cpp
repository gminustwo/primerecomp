#include "MetroidPrime/NDynamicControlHelper.hpp"

float NDynamicControlHelper::GetAnalogInput(const rstl::rc_ptr< IDynamicControl >& control, const CFinalInput& input) {
  return control ? control->GetAnalogInput(input) : 0.f;
}

float NDynamicControlHelper::GetPreviousAnalogInput(const rstl::rc_ptr< IDynamicControl >& control,
                                                    const CFinalInput& input) {
  return control ? control->GetPreviousAnalogInput(input) : 0.f;
}

bool NDynamicControlHelper::GetDigitalHeldInput(const rstl::rc_ptr< IDynamicControl >& control,
                                                const CFinalInput& input) {
  return control ? control->GetDigitalHeldInput(input) : false;
}

bool NDynamicControlHelper::GetDigitalPressedInput(const rstl::rc_ptr< IDynamicControl >& control,
                                                   const CFinalInput& input) {
  return control ? control->GetDigitalPressedInput(input) : false;
}

bool NDynamicControlHelper::GetDigitalReleasedInput(const rstl::rc_ptr< IDynamicControl >& control,
                                                    const CFinalInput& input) {
  return control ? control->GetDigitalReleasedInput(input) : false;
}

IDynamicControl::EDigitalInput NDynamicControlHelper::GetDigitalInput(const rstl::rc_ptr< IDynamicControl >& control,
                                                                      const CFinalInput& input) {
  return control ? control->GetDigitalInput(input) : IDynamicControl::kDI_None;
}
