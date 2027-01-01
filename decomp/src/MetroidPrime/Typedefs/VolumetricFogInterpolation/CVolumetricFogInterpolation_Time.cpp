#include "MetroidPrime/Typedefs/VolumetricFogInterpolation/CVolumetricFogInterpolation_Time.hpp"

#include "MetroidPrime/NVolumetricFogInterpolation.hpp"

CVolumetricFogInterpolation_Time::CVolumetricFogInterpolation_Time(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IVolumetricFogInterpolation(properties)
, mDeltaTimeModifier(IDeltaTimeModifier::BuildFromScriptData(
      rstl::static_pointer_cast< SLdrIDeltaTimeModifier >(GetData().mDeltaTimeModifier)))
, mTime(0.f) {}

CVolumetricFogInterpolation_Time::~CVolumetricFogInterpolation_Time() {}

TYPEDEF_CLASS_SOURCE(VolumetricFogInterpolation_Time, 0xecfbbf1f)
TYPEDEF_CLASS_BUILDS(VolumetricFogInterpolation_Time, VolumetricFogInterpolation)

void CVolumetricFogInterpolation_Time::UpdateInterpolation(
    const CStateManager& mgr, float dt, const SVolumetricFogDynamicData& target,
    NVolumetricFogInterpolation::SVolumetricFogInterpolationData& data) {
  if (mDeltaTimeModifier.get() != nullptr) {
    dt = mDeltaTimeModifier->GetAdjustedDeltaTime(mgr, dt);
  }
  mTime += dt;
  const float phase = GetData().mSpline.EvaluateAt(mTime, nullptr);
  NVolumetricFogInterpolation::interpolate_by_phase(target, data.mStart, phase, data.mCurrent);
  data.mDone = mTime >= GetData().mSpline.GetMaxTime();
}
