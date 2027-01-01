#pragma once

#include "MetroidPrime/ScriptLoader/SLdrIBloomEffectInterpolation.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

// How a bloom effect goes over into another.
class IBloomEffectInterpolation : public ITypedefInterface {
public:
  IBloomEffectInterpolation(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IBloomEffectInterpolation() override;

  TYPEDEF_INTERFACE(BloomEffectInterpolation);
};
CHECK_SIZEOF(IBloomEffectInterpolation, 0x18);
