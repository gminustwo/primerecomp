#pragma once

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlScriptedReal.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/IDynamicControl.hpp"

class CDynamicControlScriptedReal final : public IDynamicControl {
public:
  CDynamicControlScriptedReal(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CDynamicControlScriptedReal() override;

  TYPEDEF_CLASS(DynamicControlScriptedReal);

  float GetAnalogInput(const CFinalInput& input) const override;
  float GetPreviousAnalogInput(const CFinalInput& input) const override;
  bool GetDigitalHeldInput(const CFinalInput& input) const override;
  bool GetDigitalPressedInput(const CFinalInput& input) const override;
  bool GetDigitalReleasedInput(const CFinalInput& input) const override;
  EDigitalInput GetDigitalInput(const CFinalInput& input) const override;

  float GetValue() const;

private:
  const SLdrDynamicControlScriptedReal& GetData() const {
    return static_cast< const SLdrDynamicControlScriptedReal& >(*mProperties);
  }
};
CHECK_SIZEOF(CDynamicControlScriptedReal, 0x18);
