#pragma once

#include "Kyoto/Graphics/ExposureUsage.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CSceneTonemapParams;

// How the picture's brightness is brought to the screen's.
struct STonemapParams {
  STonemapParams();
  STonemapParams(float exposure, float x8, float xc, float x10, float x14);
  STonemapParams(float x0, float x4, float x8, float xc, float x10, float x14);

  static STonemapParams BuildLinear(float exposure);
  static STonemapParams BuildFilmic(float exposure);

  float x0_; // an exposure value
  float x4_; // another
  float x8_;
  float xc_;
  float x10_;
  float x14_;
};
CHECK_SIZEOF(STonemapParams, 0x18);

// What the shaders make of them. The name is a guess.
struct STonemapEvalParams {
  inline STonemapEvalParams()
  : mExposures(CVector4f::skZeroVector), mToeCurve(CVector4f::skZeroVector), mMidLine(CVector4f::skZeroVector)
  , mShoulderCurve(CVector4f::skZeroVector), x40_(CVector4f::skZeroVector) {}

  CVector4f mExposures; // automatic, one by that, fixed, one by that
  CVector4f mToeCurve;
  CVector4f mMidLine;
  CVector4f mShoulderCurve;
  CVector4f x40_;
};
CHECK_SIZEOF(STonemapEvalParams, 0x50);

namespace NTonemap {
float build_exposure_scalar_from_exposure_value(float value);
float build_exposure_value_from_luminance(float luminance);
float build_midgray_exposure_value_from_luminance(float luminance, float midGray);
float build_exposure_value_from_illuminance(float illuminance);
float build_illuminance_from_exposure_value(float value);
STonemapEvalParams build_tonemap_eval_params(const STonemapParams& params);
float get_auto_exposure(const STonemapEvalParams& params);
float get_auto_inverse_exposure(const STonemapEvalParams& params);
float get_static_exposure(const STonemapEvalParams& params);
float get_static_inverse_exposure(const STonemapEvalParams& params);
void set_inverse_exposure_system_value(CGraphicsDeviceContext& context, const CSceneTonemapParams& params,
                                       EExposureUsage usage);
} // namespace NTonemap
