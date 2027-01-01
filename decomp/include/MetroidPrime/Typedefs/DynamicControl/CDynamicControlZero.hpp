#pragma once

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlZero.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/IDynamicControl.hpp"

class CDynamicControlZero final : public IDynamicControl {
public:
  CDynamicControlZero(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CDynamicControlZero() override;

  TYPEDEF_CLASS(DynamicControlZero);

  float GetAnalogInput(const CFinalInput& input) const override;
  float GetPreviousAnalogInput(const CFinalInput& input) const override;
  bool GetDigitalHeldInput(const CFinalInput& input) const override;
  bool GetDigitalPressedInput(const CFinalInput& input) const override;
  bool GetDigitalReleasedInput(const CFinalInput& input) const override;
  EDigitalInput GetDigitalInput(const CFinalInput& input) const override;
};
CHECK_SIZEOF(CDynamicControlZero, 0x18);
