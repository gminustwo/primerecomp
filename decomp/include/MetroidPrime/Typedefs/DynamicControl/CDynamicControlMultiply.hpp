#pragma once

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlMultiply.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/IDynamicControl.hpp"

class CDynamicControlMultiply final : public IDynamicControl {
public:
  CDynamicControlMultiply(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CDynamicControlMultiply() override;

  TYPEDEF_CLASS(DynamicControlMultiply);

  float GetAnalogInput(const CFinalInput& input) const override;
  float GetPreviousAnalogInput(const CFinalInput& input) const override;
  bool GetDigitalHeldInput(const CFinalInput& input) const override;
  bool GetDigitalPressedInput(const CFinalInput& input) const override;
  bool GetDigitalReleasedInput(const CFinalInput& input) const override;
  EDigitalInput GetDigitalInput(const CFinalInput& input) const override;

  CDynamicControlMultiply(const rstl::rc_ptr< STypedefInterfaceProperties >& properties,
                          const rstl::rc_ptr< IDynamicControl >& first, const rstl::rc_ptr< IDynamicControl >& second);

private:
  const SLdrDynamicControlMultiply& GetData() const {
    return static_cast< const SLdrDynamicControlMultiply& >(*mProperties);
  }

  rstl::rc_ptr< IDynamicControl > mFirst;
  rstl::rc_ptr< IDynamicControl > mSecond;
};
CHECK_SIZEOF(CDynamicControlMultiply, 0x38);
