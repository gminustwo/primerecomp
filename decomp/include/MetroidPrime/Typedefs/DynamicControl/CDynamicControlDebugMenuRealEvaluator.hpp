#pragma once

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlDebugMenuRealEvaluator.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/IDynamicControl.hpp"

class CDynamicControlDebugMenuRealEvaluator final : public IDynamicControl {
public:
  CDynamicControlDebugMenuRealEvaluator(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CDynamicControlDebugMenuRealEvaluator() override;

  TYPEDEF_CLASS(DynamicControlDebugMenuRealEvaluator);

  float GetAnalogInput(const CFinalInput& input) const override;
  float GetPreviousAnalogInput(const CFinalInput& input) const override;
  bool GetDigitalHeldInput(const CFinalInput& input) const override;
  bool GetDigitalPressedInput(const CFinalInput& input) const override;
  bool GetDigitalReleasedInput(const CFinalInput& input) const override;
  EDigitalInput GetDigitalInput(const CFinalInput& input) const override;

  CDynamicControlDebugMenuRealEvaluator(const rstl::rc_ptr< STypedefInterfaceProperties >& properties,
                                        const rstl::rc_ptr< IDynamicControl >& control);
  float GetValue() const;

private:
  const SLdrDynamicControlDebugMenuRealEvaluator& GetData() const {
    return static_cast< const SLdrDynamicControlDebugMenuRealEvaluator& >(*mProperties);
  }

  rstl::rc_ptr< IDynamicControl > mControl; // name is a guess
};
CHECK_SIZEOF(CDynamicControlDebugMenuRealEvaluator, 0x28);
