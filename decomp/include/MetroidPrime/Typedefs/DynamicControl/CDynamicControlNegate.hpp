#pragma once

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlNegate.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/IDynamicControl.hpp"

class CDynamicControlNegate final : public IDynamicControl {
public:
  CDynamicControlNegate(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CDynamicControlNegate() override;

  TYPEDEF_CLASS(DynamicControlNegate);

  float GetAnalogInput(const CFinalInput& input) const override;
  float GetPreviousAnalogInput(const CFinalInput& input) const override;
  bool GetDigitalHeldInput(const CFinalInput& input) const override;
  bool GetDigitalPressedInput(const CFinalInput& input) const override;
  bool GetDigitalReleasedInput(const CFinalInput& input) const override;
  EDigitalInput GetDigitalInput(const CFinalInput& input) const override;

  CDynamicControlNegate(const rstl::rc_ptr< STypedefInterfaceProperties >& properties,
                        const rstl::rc_ptr< IDynamicControl >& control);

private:
  const SLdrDynamicControlNegate& GetData() const {
    return static_cast< const SLdrDynamicControlNegate& >(*mProperties);
  }

  rstl::rc_ptr< IDynamicControl > mControl; // name is a guess
};
CHECK_SIZEOF(CDynamicControlNegate, 0x28);
