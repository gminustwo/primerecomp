#pragma once

#include "MetroidPrime/ScriptLoader/SLdrIDynamicControl.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class CFinalInput;

// Where the value of a control comes from: a button, a stick, or what is made from other controls.
class IDynamicControl : public ITypedefInterface {
public:
  IDynamicControl(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IDynamicControl() override;

  TYPEDEF_INTERFACE(DynamicControl);

  enum EDigitalInput { kDI_None, kDI_Pressed, kDI_Released, kDI_Held }; // the names are guesses

  virtual float GetAnalogInput(const CFinalInput& input) const = 0;
  virtual float GetPreviousAnalogInput(const CFinalInput& input) const = 0;
  virtual bool GetDigitalHeldInput(const CFinalInput& input) const = 0;
  virtual bool GetDigitalPressedInput(const CFinalInput& input) const = 0;
  virtual bool GetDigitalReleasedInput(const CFinalInput& input) const = 0;
  virtual EDigitalInput GetDigitalInput(const CFinalInput& input) const = 0;
};
CHECK_SIZEOF(IDynamicControl, 0x18);
