#pragma once

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlDebugMenuRealMultiplier.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/IDynamicControl.hpp"

class CDynamicControlDebugMenuRealMultiplier final : public IDynamicControl {
public:
  CDynamicControlDebugMenuRealMultiplier(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CDynamicControlDebugMenuRealMultiplier() override;

  TYPEDEF_CLASS(DynamicControlDebugMenuRealMultiplier);

  float GetAnalogInput(const CFinalInput& input) const override;
  float GetPreviousAnalogInput(const CFinalInput& input) const override;
  bool GetDigitalHeldInput(const CFinalInput& input) const override;
  bool GetDigitalPressedInput(const CFinalInput& input) const override;
  bool GetDigitalReleasedInput(const CFinalInput& input) const override;
  EDigitalInput GetDigitalInput(const CFinalInput& input) const override;

  CDynamicControlDebugMenuRealMultiplier(const rstl::rc_ptr< STypedefInterfaceProperties >& properties,
                                         const rstl::rc_ptr< IDynamicControl >& control);
  float GetValue() const;

private:
  const SLdrDynamicControlDebugMenuRealMultiplier& GetData() const {
    return static_cast< const SLdrDynamicControlDebugMenuRealMultiplier& >(*mProperties);
  }

  rstl::rc_ptr< IDynamicControl > mControl; // name is a guess
};
CHECK_SIZEOF(CDynamicControlDebugMenuRealMultiplier, 0x28);
