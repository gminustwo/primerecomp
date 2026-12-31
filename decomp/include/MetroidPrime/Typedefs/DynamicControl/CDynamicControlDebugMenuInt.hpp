#pragma once

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlDebugMenuInt.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/IDynamicControl.hpp"

class CDynamicControlDebugMenuInt final : public IDynamicControl {
public:
  CDynamicControlDebugMenuInt(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CDynamicControlDebugMenuInt() override;

  TYPEDEF_CLASS(DynamicControlDebugMenuInt);

  float GetAnalogInput(const CFinalInput& input) const override;
  float GetPreviousAnalogInput(const CFinalInput& input) const override;
  bool GetDigitalHeldInput(const CFinalInput& input) const override;
  bool GetDigitalPressedInput(const CFinalInput& input) const override;
  bool GetDigitalReleasedInput(const CFinalInput& input) const override;
  EDigitalInput GetDigitalInput(const CFinalInput& input) const override;

  CDynamicControlDebugMenuInt(const rstl::rc_ptr< STypedefInterfaceProperties >& properties,
                              const rstl::rc_ptr< IDynamicControl >& whenEqual,
                              const rstl::rc_ptr< IDynamicControl >& otherwise);
  bool IsTrue() const;
  int GetValue() const;

private:
  const SLdrDynamicControlDebugMenuInt& GetData() const {
    return static_cast< const SLdrDynamicControlDebugMenuInt& >(*mProperties);
  }

  rstl::rc_ptr< IDynamicControl > mWhenEqual; // name is a guess
  rstl::rc_ptr< IDynamicControl > mOtherwise; // name is a guess
};
CHECK_SIZEOF(CDynamicControlDebugMenuInt, 0x38);
