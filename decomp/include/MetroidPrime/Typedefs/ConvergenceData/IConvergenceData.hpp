#pragma once

#include "MetroidPrime/ScriptLoader/SLdrIConvergenceData.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class CConvergence;

// How something gets to a target, such as a camera.
class IConvergenceData : public ITypedefInterface {
public:
  IConvergenceData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IConvergenceData() override;

  TYPEDEF_INTERFACE(ConvergenceData);

  // Both the value and the target start at 0. It belongs to the caller.
  virtual CConvergence* CreateConvergence() const = 0;
};
CHECK_SIZEOF(IConvergenceData, 0x18);
