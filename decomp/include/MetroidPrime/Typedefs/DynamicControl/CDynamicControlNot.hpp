#pragma once

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlNot.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/IDynamicControl.hpp"

class CDynamicControlNot final : public IDynamicControl {
public:
  CDynamicControlNot(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CDynamicControlNot() override;

  TYPEDEF_CLASS(DynamicControlNot);

  float GetAnalogInput(const CFinalInput& input) const override;
  float GetPreviousAnalogInput(const CFinalInput& input) const override;
  bool GetDigitalHeldInput(const CFinalInput& input) const override;
  bool GetDigitalPressedInput(const CFinalInput& input) const override;
  bool GetDigitalReleasedInput(const CFinalInput& input) const override;
  EDigitalInput GetDigitalInput(const CFinalInput& input) const override;

  CDynamicControlNot(const rstl::rc_ptr< STypedefInterfaceProperties >& properties,
                     const rstl::rc_ptr< IDynamicControl >& control);

private:
  const SLdrDynamicControlNot& GetData() const { return static_cast< const SLdrDynamicControlNot& >(*mProperties); }

  rstl::rc_ptr< IDynamicControl > mControl; // name is a guess
};
CHECK_SIZEOF(CDynamicControlNot, 0x28);
