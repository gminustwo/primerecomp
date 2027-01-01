#include "MetroidPrime/NVolumetricFogInterpolation.hpp"

#include "Kyoto/Graphics/CVolumetricFogSceneNodeProxy.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/NVolumetricFog.hpp"

static inline float Mix(float from, float to, float phase) { return from + (to - from) * phase; }

// powf(x, 0.5f)
static inline float SquareRoot(float x) {
  const float root = __builtin_fabsf(__builtin_sqrtf(x));
  return x == -__builtin_inff() ? __builtin_inff() : root;
}

static inline float GetAttenuation(const SVolumetricFogDynamicData& fog, float distance) {
  if (fog.mDistance <= 1.1920929e-7f) {
    return fog.mAttenuation[0];
  }
  const float part = distance / fog.mDistance;
  const float scaled = SquareRoot(part - 1.f >= 0.f ? 1.f : part) *
                       float(SVolumetricFogDynamicData::kNumAttenuations - 1);
  const float index = scaled + 0.5f - 0.5f;
  const uint low = uint(__builtin_floorf(index));
  const uint high = uint(CMath::CeilingF(index));
  const float lowValue = fog.mAttenuation[low];
  return lowValue + (fog.mAttenuation[high] - lowValue) * (index - float(low));
}

void NVolumetricFogInterpolation::interpolate_by_phase(const SVolumetricFogDynamicData& to,
                                                       const SVolumetricFogDynamicData& from, float phase,
                                                       SVolumetricFogDynamicData& out) {
  out.x4_ = Mix(from.x4_, to.x4_, phase);
  out.x8_ = Mix(from.x8_, to.x8_, phase);
  out.xc_ = Mix(from.xc_, to.xc_, phase);
  out.x20_ = Mix(from.x20_, to.x20_, phase);
  out.x24_ = Mix(from.x24_, to.x24_, phase);
  out.mWind = to.mWind;
  out.mColor = CColor4f::Lerp(from.mColor, to.mColor, phase);
  out.mLightColor = CColor4f::Lerp(from.mLightColor, to.mLightColor, phase);
  out.x28_ = Mix(from.x28_, to.x28_, phase);
  out.mIgnoreProbes = phase > 0.5f ? to.mIgnoreProbes : from.mIgnoreProbes;
  out.mDensity = Mix(from.mDensity, to.mDensity, phase);
  out.mDistance = Mix(from.mDistance, to.mDistance, phase);
  const float distance = out.mDistance;
  for (int i = 0; i < SVolumetricFogDynamicData::kNumAttenuations; ++i) {
    const float at = NVolumetricFog::distance_from_rasterized_spline_index(i, distance);
    out.mAttenuation[i] = Mix(GetAttenuation(from, at), GetAttenuation(to, at), phase);
  }
  out.mFadeScale = Mix(from.mFadeScale, to.mFadeScale, phase);
  out.mFadeOffset = Mix(from.mFadeOffset, to.mFadeOffset, phase);
}

SVolumetricFogDynamicData
NVolumetricFogInterpolation::compute_empty_volumetric_fog(const SVolumetricFogDynamicData& fog) {
  SVolumetricFogDynamicData empty(fog);
  if (empty.mDistance > 0.f) {
    empty.mDensity = CVolumetricFogSceneNodeProxy::CalculateDensityForParams(empty.mDistance, 1.f);
  }
  empty.mWind = fog.mWind;
  return empty;
}
