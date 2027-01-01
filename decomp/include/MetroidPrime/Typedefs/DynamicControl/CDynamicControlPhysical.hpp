#pragma once

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlPhysical.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/IDynamicControl.hpp"

class CDynamicControlPhysical final : public IDynamicControl {
public:
  CDynamicControlPhysical(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CDynamicControlPhysical() override;

  TYPEDEF_CLASS(DynamicControlPhysical);

  float GetAnalogInput(const CFinalInput& input) const override;
  float GetPreviousAnalogInput(const CFinalInput& input) const override;
  bool GetDigitalHeldInput(const CFinalInput& input) const override;
  bool GetDigitalPressedInput(const CFinalInput& input) const override;
  bool GetDigitalReleasedInput(const CFinalInput& input) const override;
  EDigitalInput GetDigitalInput(const CFinalInput& input) const override;

private:
  const SLdrDynamicControlPhysical& GetData() const {
    return static_cast< const SLdrDynamicControlPhysical& >(*mProperties);
  }
};
CHECK_SIZEOF(CDynamicControlPhysical, 0x18);
