#pragma once

#include "MetroidPrime/ScriptLoader/SLdrVolumetricFogInterpolation_Time.hpp"
#include "MetroidPrime/Typedefs/DeltaTimeModifier/IDeltaTimeModifier.hpp"
#include "MetroidPrime/Typedefs/VolumetricFogInterpolation/IVolumetricFogInterpolation.hpp"

class CVolumetricFogInterpolation_Time : public IVolumetricFogInterpolation {
public:
  CVolumetricFogInterpolation_Time(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CVolumetricFogInterpolation_Time() override;

  TYPEDEF_CLASS(VolumetricFogInterpolation_Time);

  void UpdateInterpolation(const CStateManager& mgr, float dt, const SVolumetricFogDynamicData& target,
                           NVolumetricFogInterpolation::SVolumetricFogInterpolationData& data) override;

private:
  const SLdrVolumetricFogInterpolation_Time& GetData() const {
    return static_cast< const SLdrVolumetricFogInterpolation_Time& >(*mProperties);
  }

  rstl::auto_ptr< IDeltaTimeModifier > mDeltaTimeModifier;
  float mTime;
};
CHECK_SIZEOF(CVolumetricFogInterpolation_Time, 0x30);
