#include "Kyoto/Graphics/CLight.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Math/FastSqrt.hpp"
#include "libm.h"

static const CVector3f skDefaultPosition = CVector3f::skZeroVector;
static const CVector3f skDefaultDirection = CVector3f::skUpVector;

static constexpr float skMinFade = 0.001f;
static constexpr float skFarAway = 1.0e8f; // where a directional light stands

struct SAttenuationCurve {
  ELightDistanceAttn mType;
  CVector4f mCoefficients;
};

// All go from 1 to 0 but the first, which stays at 1.
static inline const SAttenuationCurve& GetAttenuationCurve(ELightDistanceAttn type) {
  static const SAttenuationCurve skCurves[] = {
      {kLDA_None, CVector4f(0.0f, 0.0f, 0.0f, 1.0f)},
      {kLDA_Linear, CVector4f(0.0f, 0.0f, -1.0f, 1.0f)},
      {kLDA_Quadratic, CVector4f(0.0f, 1.0f, -2.0f, 1.0f)},
      {kLDA_Smooth, CVector4f(2.0f, -3.0f, 0.0f, 1.0f)},
  };
  return skCurves[type];
}

SLightDistanceAttenuation::SLightDistanceAttenuation(ELightDistanceAttn type, float start,
                                                     float end, const CVector4f& coefficients,
                                                     const CVector2f& scaleBias)
: mType(type), mStart(start), mEnd(end), mCoefficients(coefficients), mScaleBias(scaleBias) {}

SLightDistanceAttenuation SLightDistanceAttenuation::FromValues(ELightDistanceAttn type,
                                                                float start, float end) {
  const float last = start >= end ? start + skMinFade : end;
  const float length = last - start;
  return SLightDistanceAttenuation(type, start, last, GetAttenuationCurve(type).mCoefficients,
                                   CVector2f(1.0f / length, -start / length));
}

SLightDistanceAttenuation SLightDistanceAttenuation::None() {
  return FromValues(kLDA_None, 0.0f, 1.0f);
}

float SLightDistanceAttenuation::ComputeAttenuationForDistance(
    const SLightDistanceAttenuation& attenuation, float distance) {
  const float t = CMath::Clamp(0.0f,
                               attenuation.mScaleBias.GetX() * distance +
                                   attenuation.mScaleBias.GetY(),
                               1.0f);
  const CVector4f& c = attenuation.mCoefficients;
  return ((c.GetX() * t + c.GetY()) * t + c.GetZ()) * t + c.GetW();
}

bool SLightDistanceAttenuation::IsTrivial(const SLightDistanceAttenuation& attenuation) {
  const CVector4f& c = attenuation.mCoefficients;
  return c.GetX() == 0.0f && c.GetY() == 0.0f && c.GetZ() == 0.0f && c.GetW() == 1.0f;
}

SLightAngleAttenuation::SLightAngleAttenuation(const CVector2f& scaleBias, const CAbsAngle& inner,
                                               const CAbsAngle& outer)
: mScaleBias(scaleBias), mInner(inner), mOuter(outer) {}

SLightAngleAttenuation SLightAngleAttenuation::FromValues(const CAbsAngle& inner,
                                                          const CAbsAngle& outer) {
  const CAbsAngle last = inner.AsRadians() >= outer.AsRadians()
                             ? CAbsAngle::FromRadians(inner.AsRadians() + skMinFade)
                             : outer;
  const float innerCos = CMath::FastCosR(inner.AsRadians());
  const float outerCos = CMath::FastCosR(last.AsRadians());
  const float length = innerCos - outerCos;
  return SLightAngleAttenuation(CVector2f(1.0f / length, -outerCos / length), inner, last);
}

SLightAngleAttenuation SLightAngleAttenuation::Constant(float value, const CAbsAngle& inner,
                                                        const CAbsAngle& outer) {
  return SLightAngleAttenuation(CVector2f(0.0f, value), inner, outer);
}

SLightAngleAttenuation SLightAngleAttenuation::None() {
  return Constant(1.0f, CAbsAngle::FromDegrees(179.5f), CAbsAngle::FromDegrees(179.999f));
}

float SLightAngleAttenuation::ComputeAttenuationForAngleCos(
    const SLightAngleAttenuation& attenuation, float angleCos) {
  return CMath::Clamp(
      0.0f, attenuation.mScaleBias.GetX() * angleCos + attenuation.mScaleBias.GetY(), 1.0f);
}

bool SLightAngleAttenuation::IsTrivial(const SLightAngleAttenuation& attenuation) {
  return attenuation.mScaleBias == CVector2f(0.0f, 1.0f);
}

SLightColors::SLightColors(const CColor4f& color) : mColor(color) {}
SLightColors SLightColors::Black() { return SLightColors(CColor4f(0.0f, 0.0f, 0.0f, 1.0f)); }
void SLightColors::Lerp(SLightColors& out, const SLightColors& a, const SLightColors& b, float t) {
  out.mColor = CColor4f::Lerp(a.mColor, b.mColor, t);
}

CLight CLight::CreateAmbientLight(const CColor4f& color, const SLightIntensity& intensity) {
  return CLight(kLT_Ambient, SLightColors(color), skDefaultPosition, skDefaultDirection, intensity,
                SLightDistanceAttenuation::None(), SLightAngleAttenuation::None());
}
CLight CLight::CreatePointLight(const SLightColors& colors, const CVector3f& position,
                                const SLightIntensity& intensity,
                                const SLightDistanceAttenuation& distanceAttn) {
  return CLight(kLT_Point, colors, position, skDefaultDirection, intensity, distanceAttn,
                SLightAngleAttenuation::None());
}
CLight CLight::CreateDirectionalLight(const SLightColors& colors, const SLightIntensity& intensity,
                                      const CVector3f& direction) {
  return CLight(kLT_Directional, colors, direction * -skFarAway, direction, intensity,
                SLightDistanceAttenuation::None(), SLightAngleAttenuation::None());
}
CLight CLight::CreateSpotLight(const SLightColors& colors, const CVector3f& position,
                               const CVector3f& direction, const SLightIntensity& intensity,
                               const SLightDistanceAttenuation& distanceAttn,
                               const SLightAngleAttenuation& angleAttn) {
  return CLight(kLT_Spot, colors, position, direction, intensity, distanceAttn, angleAttn);
}
CLight CLight::CreateCustom(ELightType type, const SLightColors& colors, const CVector3f& position,
                            const CVector3f& direction, const SLightIntensity& intensity,
                            const SLightDistanceAttenuation& distanceAttn,
                            const SLightAngleAttenuation& angleAttn) {
  return CLight(type, colors, position, direction, intensity, distanceAttn, angleAttn);
}
CLight CLight::CreateInvalidLight() {
  return CLight(kLT_Invalid, SLightColors::Black(), CVector3f::skZeroVector,
                CVector3f::skRightVector, SLightIntensity(1.0f), SLightDistanceAttenuation::None(),
                SLightAngleAttenuation::None());
}
CLight CLight::CreateBlackAmbientLight() {
  return CreateAmbientLight(CColor4f(0.0f, 0.0f, 0.0f, 1.0f), SLightIntensity(1.0f));
}
CLight CLight::CreatePointLightToEmulateDirectional(const CLight& light) {
  return CLight(kLT_Point, light.mColors, light.mDirection * -skFarAway, skDefaultDirection,
                light.mIntensity, SLightDistanceAttenuation::None(),
                SLightAngleAttenuation::None());
}

CLight::CLight(ELightType type, const SLightColors& colors, const CVector3f& position,
               const CVector3f& direction, const SLightIntensity& intensity,
               const SLightDistanceAttenuation& distanceAttn,
               const SLightAngleAttenuation& angleAttn)
: mType(type)
, mColors(colors)
, mScaledColor(CColor4f::ScaleRGB(colors.mColor, intensity.mValue))
, mPosition(position)
, mDirection(direction)
, mIntensity(intensity)
, mDistanceAttn(distanceAttn)
, mAngleAttn(angleAttn)
, x74_(0.0f)
, mInfluenceBounds(CAABox::skInvertedBox)
, mInfluenceSphere(CVector3f::skZeroVector, 1.0f)
, mDistanceAttnTrivial(SLightDistanceAttenuation::IsTrivial(distanceAttn))
, mAngleAttnTrivial(SLightAngleAttenuation::IsTrivial(angleAttn)) {
  if (mType != kLT_Invalid) {
    RebuildInfluencePrimitives();
  }
}

// A box and a sphere around everything that the light reaches.
void CLight::RebuildInfluencePrimitives() {
  if (mType == kLT_Ambient || mType == kLT_Directional || mDistanceAttn.mType == kLDA_None) {
    mInfluenceBounds = CAABox::skInvertedBox;
    return;
  }
  const float range = mDistanceAttn.mEnd;
  if (mType != kLT_Spot) {
    const CVector3f extent(range, range, range);
    mInfluenceBounds = CAABox(mPosition - extent, extent + mPosition);
    mInfluenceSphere = CSphere(mPosition, range);
    return;
  }
  const CTransform4f xf = CTransform4f::LookAt(mPosition, mPosition + mDirection,
                                               CVector3f::skUpVector, 0.001f);
  const float outer = mAngleAttn.mOuter.AsRadians();
  const float outerCos = CMath::FastCosR(outer);
  const float outerSin = CMath::FastSinR(outer);
  const float side = range * (outerSin * FastReciprocalF(outerCos));
  mInfluenceBounds = CAABox::skInvertedBox;
  mInfluenceBounds.AccumulateBounds(mPosition);
  mInfluenceBounds.AccumulateBounds(xf * CVector3f(-side, -side, range));
  mInfluenceBounds.AccumulateBounds(xf * CVector3f(-side, side, range));
  mInfluenceBounds.AccumulateBounds(xf * CVector3f(side, -side, range));
  mInfluenceBounds.AccumulateBounds(xf * CVector3f(side, side, range));

  // A narrow cone's sphere goes through its tip and its rim, a wide one's sits in the cap's plane.
  float distance;
  float radius;
  if (outerCos >= 0.70710677f) {
    distance = CMath::NeonMax(range * FastReciprocalF(outerCos + outerCos), 0.0f);
    radius = distance;
  } else {
    distance = CMath::NeonMax(range * outerCos, 0.0f);
    radius = range * outerSin;
  }
  mInfluenceSphere = CSphere(mDirection * distance + mPosition, radius);
}

void CLight::SetDirection(const CVector3f& direction) {
  mDirection = direction;
  if (mType == kLT_Directional) {
    mPosition = direction * -skFarAway;
  }
  RebuildInfluencePrimitives();
}
void CLight::SetColors(const SLightColors& colors) {
  mColors = colors;
  mScaledColor = CColor4f::ScaleRGB(mColors.mColor, mIntensity.mValue);
}
void CLight::SetLightIntensity(const SLightIntensity& intensity) {
  mIntensity = intensity;
  mScaledColor = CColor4f::ScaleRGB(mColors.mColor, mIntensity.mValue);
}
void CLight::SetDistanceAttn(const SLightDistanceAttenuation& attenuation) {
  mDistanceAttn = attenuation;
  mDistanceAttnTrivial = SLightDistanceAttenuation::IsTrivial(attenuation);
  RebuildInfluencePrimitives();
}
void CLight::SetAngleAttn(const SLightAngleAttenuation& attenuation) {
  mAngleAttn = attenuation;
  mAngleAttnTrivial = SLightAngleAttenuation::IsTrivial(attenuation);
  RebuildInfluencePrimitives();
}

float CLight::GetDistanceAttnAtPoint(const CVector3f& point) const {
  const CVector3f offset = mPosition - point;
  return SLightDistanceAttenuation::ComputeAttenuationForDistance(mDistanceAttn,
                                                                  FastSqrtF(offset.MagSquared()));
}
float CLight::GetAngleAttnAtPoint(const CVector3f& point) const {
  const CVector3f direction = (point - mPosition).AsNormalizedOrZero();
  return SLightAngleAttenuation::ComputeAttenuationForAngleCos(
      mAngleAttn, CVector3f::Dot(mDirection, direction));
}

float CLight::GetAttnAtPoint(const CVector3f& point) const {
  if (mDistanceAttnTrivial && mAngleAttnTrivial) {
    return 1.0f;
  }
  const CVector3f offset = point - mPosition;
  const float distance = offset.Magnitude();
  float distanceAttn = 1.0f;
  if (!mDistanceAttnTrivial) {
    distanceAttn = SLightDistanceAttenuation::ComputeAttenuationForDistance(mDistanceAttn, distance);
  }
  float angleAttn = 1.0f;
  if (!mAngleAttnTrivial) {
    const CVector3f direction =
        distance > 0.0f ? offset * FastReciprocalF(distance) : CVector3f::skZeroVector;
    angleAttn = SLightAngleAttenuation::ComputeAttenuationForAngleCos(
        mAngleAttn, CVector3f::Dot(direction, mDirection));
  }
  return distanceAttn * angleAttn;
}

float CLight::GetAttnAtSphere(const CVector3f& center, float radius) const {
  if (mDistanceAttnTrivial && mAngleAttnTrivial) {
    return 1.0f;
  }
  const CVector3f offset = center - mPosition;
  const float distance = offset.Magnitude();
  float distanceAttn = 1.0f;
  if (!mDistanceAttnTrivial) {
    distanceAttn = SLightDistanceAttenuation::ComputeAttenuationForDistance(
        mDistanceAttn, CMath::FastMax(0.0f, distance - radius));
  }
  float angleAttn = 1.0f;
  if (!mAngleAttnTrivial) {
    const CVector3f direction =
        distance > 0.0f ? offset * FastReciprocalF(distance) : CVector3f::skZeroVector;
    const float angle =
        CMath::FastArcCosR(CMath::Clamp(-1.0f, CVector3f::Dot(direction, mDirection), 1.0f));
    const float nearest = CMath::FastMax(angle - float(atan2(radius, distance)), 0.0f);
    angleAttn = SLightAngleAttenuation::ComputeAttenuationForAngleCos(mAngleAttn,
                                                                      CMath::FastCosR(nearest));
  }
  return distanceAttn * angleAttn;
}

bool CLight::IsPositional() const { return mType == kLT_Point || mType == kLT_Spot; }
bool CLight::IsDirectional() const { return mType == kLT_Directional || mType == kLT_Spot; }
float CLight::GetInfluenceRadius() const {
  return mDistanceAttn.mType != kLDA_None ? mDistanceAttn.mEnd : 2.0f * skFarAway;
}

SLightIntensity SLightIntensity::Default() { return SLightIntensity(1.f); }
