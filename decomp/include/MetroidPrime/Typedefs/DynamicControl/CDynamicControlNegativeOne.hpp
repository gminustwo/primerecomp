#pragma once

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlNegativeOne.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/IDynamicControl.hpp"

class CDynamicControlNegativeOne final : public IDynamicControl {
public:
  CDynamicControlNegativeOne(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CDynamicControlNegativeOne() override;

  TYPEDEF_CLASS(DynamicControlNegativeOne);

  float GetAnalogInput(const CFinalInput& input) const override;
  float GetPreviousAnalogInput(const CFinalInput& input) const override;
  bool GetDigitalHeldInput(const CFinalInput& input) const override;
  bool GetDigitalPressedInput(const CFinalInput& input) const override;
  bool GetDigitalReleasedInput(const CFinalInput& input) const override;
  EDigitalInput GetDigitalInput(const CFinalInput& input) const override;
};
CHECK_SIZEOF(CDynamicControlNegativeOne, 0x18);
