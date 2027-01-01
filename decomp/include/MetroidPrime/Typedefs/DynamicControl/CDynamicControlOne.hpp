#pragma once

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlOne.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/IDynamicControl.hpp"

class CDynamicControlOne final : public IDynamicControl {
public:
  CDynamicControlOne(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CDynamicControlOne() override;

  TYPEDEF_CLASS(DynamicControlOne);

  float GetAnalogInput(const CFinalInput& input) const override;
  float GetPreviousAnalogInput(const CFinalInput& input) const override;
  bool GetDigitalHeldInput(const CFinalInput& input) const override;
  bool GetDigitalPressedInput(const CFinalInput& input) const override;
  bool GetDigitalReleasedInput(const CFinalInput& input) const override;
  EDigitalInput GetDigitalInput(const CFinalInput& input) const override;
};
CHECK_SIZEOF(CDynamicControlOne, 0x18);
