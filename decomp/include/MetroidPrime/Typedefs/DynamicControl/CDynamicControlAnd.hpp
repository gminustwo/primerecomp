#pragma once

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlAnd.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/IDynamicControl.hpp"

class CDynamicControlAnd final : public IDynamicControl {
public:
  CDynamicControlAnd(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CDynamicControlAnd() override;

  TYPEDEF_CLASS(DynamicControlAnd);

  float GetAnalogInput(const CFinalInput& input) const override;
  float GetPreviousAnalogInput(const CFinalInput& input) const override;
  bool GetDigitalHeldInput(const CFinalInput& input) const override;
  bool GetDigitalPressedInput(const CFinalInput& input) const override;
  bool GetDigitalReleasedInput(const CFinalInput& input) const override;
  EDigitalInput GetDigitalInput(const CFinalInput& input) const override;

  CDynamicControlAnd(const rstl::rc_ptr< STypedefInterfaceProperties >& properties,
                     const rstl::rc_ptr< IDynamicControl >& first, const rstl::rc_ptr< IDynamicControl >& second);

private:
  const SLdrDynamicControlAnd& GetData() const { return static_cast< const SLdrDynamicControlAnd& >(*mProperties); }

  rstl::rc_ptr< IDynamicControl > mFirst;
  rstl::rc_ptr< IDynamicControl > mSecond;
};
CHECK_SIZEOF(CDynamicControlAnd, 0x38);
