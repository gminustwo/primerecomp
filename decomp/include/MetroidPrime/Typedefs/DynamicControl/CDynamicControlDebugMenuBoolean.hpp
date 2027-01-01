#pragma once

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlDebugMenuBoolean.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/IDynamicControl.hpp"

class CDynamicControlDebugMenuBoolean final : public IDynamicControl {
public:
  CDynamicControlDebugMenuBoolean(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CDynamicControlDebugMenuBoolean() override;

  TYPEDEF_CLASS(DynamicControlDebugMenuBoolean);

  float GetAnalogInput(const CFinalInput& input) const override;
  float GetPreviousAnalogInput(const CFinalInput& input) const override;
  bool GetDigitalHeldInput(const CFinalInput& input) const override;
  bool GetDigitalPressedInput(const CFinalInput& input) const override;
  bool GetDigitalReleasedInput(const CFinalInput& input) const override;
  EDigitalInput GetDigitalInput(const CFinalInput& input) const override;

  CDynamicControlDebugMenuBoolean(const rstl::rc_ptr< STypedefInterfaceProperties >& properties,
                                  const rstl::rc_ptr< IDynamicControl >& whenEqual,
                                  const rstl::rc_ptr< IDynamicControl >& otherwise);
  bool IsTrue() const;

private:
  const SLdrDynamicControlDebugMenuBoolean& GetData() const {
    return static_cast< const SLdrDynamicControlDebugMenuBoolean& >(*mProperties);
  }

  rstl::rc_ptr< IDynamicControl > mWhenEqual; // name is a guess
  rstl::rc_ptr< IDynamicControl > mOtherwise; // name is a guess
};
CHECK_SIZEOF(CDynamicControlDebugMenuBoolean, 0x38);
