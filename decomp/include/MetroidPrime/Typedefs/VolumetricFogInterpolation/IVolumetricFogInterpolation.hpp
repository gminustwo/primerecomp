#pragma once

#include "MetroidPrime/ScriptLoader/SLdrIVolumetricFogInterpolation.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class CStateManager;
struct SVolumetricFogDynamicData;

namespace NVolumetricFogInterpolation {
struct SVolumetricFogInterpolationData;
} // namespace NVolumetricFogInterpolation

// How the fog goes over into another.
class IVolumetricFogInterpolation : public ITypedefInterface {
public:
  IVolumetricFogInterpolation(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IVolumetricFogInterpolation() override;

  TYPEDEF_INTERFACE(VolumetricFogInterpolation);

  virtual void UpdateInterpolation(const CStateManager& mgr, float dt, const SVolumetricFogDynamicData& target,
                                   NVolumetricFogInterpolation::SVolumetricFogInterpolationData& data) = 0;
};
CHECK_SIZEOF(IVolumetricFogInterpolation, 0x18);
