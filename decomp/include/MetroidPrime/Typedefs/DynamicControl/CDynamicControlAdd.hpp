#pragma once

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlAdd.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/IDynamicControl.hpp"

class CDynamicControlAdd final : public IDynamicControl {
public:
  CDynamicControlAdd(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CDynamicControlAdd() override;

  TYPEDEF_CLASS(DynamicControlAdd);

  float GetAnalogInput(const CFinalInput& input) const override;
  float GetPreviousAnalogInput(const CFinalInput& input) const override;
  bool GetDigitalHeldInput(const CFinalInput& input) const override;
  bool GetDigitalPressedInput(const CFinalInput& input) const override;
  bool GetDigitalReleasedInput(const CFinalInput& input) const override;
  EDigitalInput GetDigitalInput(const CFinalInput& input) const override;

  CDynamicControlAdd(const rstl::rc_ptr< STypedefInterfaceProperties >& properties,
                     const rstl::rc_ptr< IDynamicControl >& first, const rstl::rc_ptr< IDynamicControl >& second);

private:
  const SLdrDynamicControlAdd& GetData() const { return static_cast< const SLdrDynamicControlAdd& >(*mProperties); }

  rstl::rc_ptr< IDynamicControl > mFirst;
  rstl::rc_ptr< IDynamicControl > mSecond;
};
CHECK_SIZEOF(CDynamicControlAdd, 0x38);
