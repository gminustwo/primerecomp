#include "Kyoto/Graphics/NMaterialRainMPT.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"

static const float skFadeInTime = 0.1f;
static const float skDryTime = -2.f;
static const float skStepFadeTime = 0.4f;
static const float skStepSize = 0.3125f;
static const float skSteepest = 0.859375f; // two steps and three quarters

// More than one step up or down.
static inline bool is_steep(int step) { return uint(step + 1) > 2; }

// The arm's direction is cut into steps, so that the drops stay where they are while it moves a little.
void NMaterialRainMPT::update_rain_params(bool raining, bool follow, float dt, const CTransform4f& xf,
                                          SRainMaterialParams& params) {
  params.mIntensity =
      CMath::Clamp(0.f, dt / (raining ? skFadeInTime : skDryTime) + params.mIntensity, 1.f);
  if (!(params.mIntensity > 1.1920929e-07f)) {
    return;
  }
  CVector3f direction = CVector3f(xf.Get(0, 2), xf.Get(1, 2), xf.Get(2, 2)).AsNormalizedOrZero();
  const float up = CMath::Clamp(-skSteepest, direction.GetY(), skSteepest) / skStepSize;
  const int step = int(up);
  direction = CVector3f(direction.GetX(), (up - float(step)) * skStepSize, direction.GetZ()).AsNormalizedOrZero();
  const CMatrix3f look =
      CTransform4f::LookAt(CVector3f::skZeroVector, direction, CVector3f::skUpVector, 1.9073486e-06f).BuildMatrix3f();
  const float scale = 1.f / look.Determinant();
  const float m00 = look.Get(0, 0), m01 = look.Get(0, 1), m02 = look.Get(0, 2);
  const float m10 = look.Get(1, 0), m11 = look.Get(1, 1), m12 = look.Get(1, 2);
  const float m20 = look.Get(2, 0), m21 = look.Get(2, 1), m22 = look.Get(2, 2);
  float(&out)[3][3] = params.mRotation;
  out[0][0] = scale * (m11 * m22 - m12 * m21);
  out[0][1] = scale * -(m22 * m01 - m21 * m02);
  out[0][2] = scale * (m12 * m01 - m11 * m02);
  out[1][0] = scale * -(m22 * m10 - m12 * m20);
  out[1][1] = scale * (m22 * m00 - m02 * m20);
  out[1][2] = scale * -(m12 * m00 - m02 * m10);
  out[2][0] = scale * (m21 * m10 - m11 * m20);
  out[2][1] = scale * -(m21 * m00 - m01 * m20);
  out[2][2] = scale * (m11 * m00 - m01 * m10);
  if (!params.xc_) {
    params.mTime += dt;
    params.x4_ = CMath::Clamp(0.f, params.mTime / skStepFadeTime, 1.f);
    if (params.mTime >= skStepFadeTime) {
      params.xc_ = true;
      params.x8_ = 0;
    }
  } else if (params.mStep != step && follow) {
    params.mTime = 0.f;
    params.xc_ = false;
    params.x4_ = 0.f;
    params.x8_ = is_steep(params.mStep) != is_steep(step);
    params.mStep = step;
  }
}

void NMaterialRainMPT::clear_rain_intensity(SRainMaterialParams& params) { params.mIntensity = 0.f; }
