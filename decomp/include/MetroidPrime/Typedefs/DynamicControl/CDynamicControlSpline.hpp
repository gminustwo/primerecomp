#pragma once

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlSpline.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/IDynamicControl.hpp"

class CDynamicControlSpline final : public IDynamicControl {
public:
  CDynamicControlSpline(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CDynamicControlSpline() override;

  TYPEDEF_CLASS(DynamicControlSpline);

  float GetAnalogInput(const CFinalInput& input) const override;
  float GetPreviousAnalogInput(const CFinalInput& input) const override;
  bool GetDigitalHeldInput(const CFinalInput& input) const override;
  bool GetDigitalPressedInput(const CFinalInput& input) const override;
  bool GetDigitalReleasedInput(const CFinalInput& input) const override;
  EDigitalInput GetDigitalInput(const CFinalInput& input) const override;

  CDynamicControlSpline(const rstl::rc_ptr< STypedefInterfaceProperties >& properties,
                        const rstl::rc_ptr< IDynamicControl >& control);

private:
  const SLdrDynamicControlSpline& GetData() const {
    return static_cast< const SLdrDynamicControlSpline& >(*mProperties);
  }

  rstl::rc_ptr< IDynamicControl > mControl; // name is a guess
};
CHECK_SIZEOF(CDynamicControlSpline, 0x28);
