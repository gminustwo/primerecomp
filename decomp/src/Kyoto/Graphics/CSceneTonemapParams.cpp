#include "Kyoto/Graphics/CSceneTonemapParams.hpp"

#include "Kyoto/Graphics/STonemapParams.hpp"

CSceneTonemapParams::CSceneTonemapParams()
: mAutoInverseExposure(1.0f), mAutoExposure(1.0f), mStaticInverseExposure(1.0f), mStaticExposure(1.0f) {}

CSceneTonemapParams::CSceneTonemapParams(const STonemapParams& params)
: mAutoInverseExposure(1.0f), mAutoExposure(1.0f), mStaticInverseExposure(1.0f), mStaticExposure(1.0f) {
  const STonemapEvalParams eval = NTonemap::build_tonemap_eval_params(params);
  mAutoExposure = NTonemap::get_auto_exposure(eval);
  mAutoInverseExposure = NTonemap::get_auto_inverse_exposure(eval);
  mStaticExposure = NTonemap::get_static_exposure(eval);
  mStaticInverseExposure = NTonemap::get_static_inverse_exposure(eval);
}

float CSceneTonemapParams::GetInverseExposure(EExposureUsage usage) const {
  return (usage & 1) != 0 ? mAutoInverseExposure : mStaticInverseExposure;
}

float CSceneTonemapParams::GetExposure(EExposureUsage usage) const {
  return (usage & 1) != 0 ? mAutoExposure : mStaticExposure;
}
