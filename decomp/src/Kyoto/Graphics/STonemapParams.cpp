#include "Kyoto/Graphics/STonemapParams.hpp"

#include "Kyoto/Graphics/CColorGradeData.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CSceneTonemapParams.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"

#include "libm.h"

STonemapParams::STonemapParams() : x0_(3.0f), x4_(3.0f), x8_(0.25f), xc_(0.0f), x10_(0.0f), x14_(0.0f) {}

STonemapParams::STonemapParams(float exposure, float x8, float xc, float x10, float x14)
: x0_(exposure), x4_(exposure), x8_(x8), xc_(xc), x10_(x10), x14_(x14) {}

STonemapParams::STonemapParams(float x0, float x4, float x8, float xc, float x10, float x14)
: x0_(x0), x4_(x4), x8_(x8), xc_(xc), x10_(x10), x14_(x14) {}

STonemapParams STonemapParams::BuildLinear(float exposure) {
  return STonemapParams(exposure, 0.25f, 0.0f, 0.0f, 1.0f);
}

STonemapParams STonemapParams::BuildFilmic(float exposure) {
  return STonemapParams(exposure, 0.18f, 0.3f, 0.6f, 0.15f);
}

SColorGradeLutEntry::SColorGradeLutEntry(const CToken* lut, float weight) : mLut(lut), mWeight(weight) {}

CColorGradeData::CColorGradeData() {}

CColorGradeData::CColorGradeData(const rstl::reserved_vector< SColorGradeLutEntry, 4 >& luts) : mLuts(luts) {}

bool CColorGradeData::IsValid() const { return !mLuts.empty(); }

namespace NTonemap {

float build_exposure_scalar_from_exposure_value(float value) { return exp2f(3.0f - value); }

float build_exposure_value_from_luminance(float luminance) { return CMath::LogBase2f(luminance) + 3.0f; }

float build_midgray_exposure_value_from_luminance(float luminance, float midGray) {
  return CMath::LogBase2f(luminance / midGray) + 3.0f;
}

float build_exposure_value_from_illuminance(float illuminance) { return CMath::LogBase2f(illuminance / 2.5f); }

float build_illuminance_from_exposure_value(float value) { return exp2f(value) * 2.5f; }

// A straight line between a cubic curve for the dark parts and another curve for the bright ones. The line goes through
// a middle gray of a quarter.
STonemapEvalParams build_tonemap_eval_params(const STonemapParams& params) {
  STonemapEvalParams eval;
  const float autoExposure = build_exposure_scalar_from_exposure_value(params.x0_);
  const float autoInverse = FastReciprocalF(autoExposure);
  const float staticExposure = build_exposure_scalar_from_exposure_value(params.x4_);
  const float staticInverse = FastReciprocalF(staticExposure);
  eval.mExposures = CVector4f(autoExposure, autoInverse, staticExposure, staticInverse);

  const float start = params.x8_;
  const float start2 = start * start;
  const float start3 = start * start2;
  const float minAngle = float(atan2(0.25, params.x8_));
  const float maxAngle = float(atan2(0.75, params.x8_));
  const float slope = tanf(params.xc_ * (maxAngle - minAngle) + minAngle);
  const float offset = 0.25f - slope * params.x8_;

  float toe = CMath::FastMin((0.75f / params.x8_ - slope) * 0.5f, slope);
  toe = toe + params.x10_ * (0.0f - toe);
  eval.mToeCurve = CVector4f((slope + toe) / start2 - 0.5f / start3, 0.75f / start2 - (slope + (toe + toe)) / params.x8_,
                             toe, 0.0f);

  const float shoulderStart = params.x14_ * 0.75f + 0.25f;
  const float shoulderRange = 1.0f - shoulderStart;
  const float end = params.x8_ + ((0.75f / slope + params.x8_) - params.x8_) * params.x14_;
  const float scale = shoulderRange > 0.0f ? slope / shoulderRange : 0.0f;
  eval.mMidLine = CVector4f(slope, offset, params.x8_, end);
  eval.mShoulderCurve = CVector4f(shoulderRange, scale, scale * -end, shoulderStart);
  return eval;
}

float get_auto_exposure(const STonemapEvalParams& params) { return params.mExposures.GetX(); }
float get_auto_inverse_exposure(const STonemapEvalParams& params) { return params.mExposures.GetY(); }
float get_static_exposure(const STonemapEvalParams& params) { return params.mExposures.GetZ(); }
float get_static_inverse_exposure(const STonemapEvalParams& params) { return params.mExposures.GetW(); }

void set_inverse_exposure_system_value(CGraphicsDeviceContext& context, const CSceneTonemapParams& params,
                                       EExposureUsage usage) {
  context.SystemValues().SetInverseTonemapExposure(params.GetInverseExposure(usage));
}

} // namespace NTonemap
