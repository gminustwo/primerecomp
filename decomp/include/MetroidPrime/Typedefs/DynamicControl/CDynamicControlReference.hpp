#pragma once

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlReference.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/IDynamicControl.hpp"

class CDynamicControlReference final : public IDynamicControl {
public:
  CDynamicControlReference(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CDynamicControlReference() override;

  TYPEDEF_CLASS(DynamicControlReference);

  float GetAnalogInput(const CFinalInput& input) const override;
  float GetPreviousAnalogInput(const CFinalInput& input) const override;
  bool GetDigitalHeldInput(const CFinalInput& input) const override;
  bool GetDigitalPressedInput(const CFinalInput& input) const override;
  bool GetDigitalReleasedInput(const CFinalInput& input) const override;
  EDigitalInput GetDigitalInput(const CFinalInput& input) const override;

private:
  const SLdrDynamicControlReference& GetData() const {
    return static_cast< const SLdrDynamicControlReference& >(*mProperties);
  }
};
CHECK_SIZEOF(CDynamicControlReference, 0x18);
