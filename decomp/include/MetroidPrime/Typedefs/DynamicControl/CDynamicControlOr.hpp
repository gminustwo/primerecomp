#pragma once

#include "MetroidPrime/ScriptLoader/SLdrDynamicControlOr.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/IDynamicControl.hpp"

class CDynamicControlOr final : public IDynamicControl {
public:
  CDynamicControlOr(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CDynamicControlOr() override;

  TYPEDEF_CLASS(DynamicControlOr);

  float GetAnalogInput(const CFinalInput& input) const override;
  float GetPreviousAnalogInput(const CFinalInput& input) const override;
  bool GetDigitalHeldInput(const CFinalInput& input) const override;
  bool GetDigitalPressedInput(const CFinalInput& input) const override;
  bool GetDigitalReleasedInput(const CFinalInput& input) const override;
  EDigitalInput GetDigitalInput(const CFinalInput& input) const override;

  CDynamicControlOr(const rstl::rc_ptr< STypedefInterfaceProperties >& properties,
                    const rstl::rc_ptr< IDynamicControl >& first, const rstl::rc_ptr< IDynamicControl >& second);

private:
  const SLdrDynamicControlOr& GetData() const { return static_cast< const SLdrDynamicControlOr& >(*mProperties); }

  rstl::rc_ptr< IDynamicControl > mFirst;
  rstl::rc_ptr< IDynamicControl > mSecond;
};
CHECK_SIZEOF(CDynamicControlOr, 0x38);
