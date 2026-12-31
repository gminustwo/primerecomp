#include "Kyoto/Math/CVector2f.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "libm.h"

const CVector2f svector2_Identity(0.f, 0.f);

const CVector2f CVector2f::skZeroVector(0.f, 0.f);
const CVector2f CVector2f::skOneVector(1.f, 1.f);
const float CVector2f::skMinNormalizableMagnitude = 1e-14f;
const float CVector2f::skMaxMagnitudeErrorAfterNormalize = 1e-5f;

CVector2f& CVector2f::Normalize() { return *this /= Magnitude(); }

float CVector2f::Magnitude() const { return CMath::SqrtF(MagSquared()); }

CVector2f& CVector2f::NormalizeOrZero() {
  if (!IsNormalizable()) {
    *this = CVector2f(0.f, 0.f);
    return *this;
  }
  return Normalize();
}

bool CVector2f::IsNormalizable() const {
  if (!CMath::IsFinite(mX)) {
    return false;
  }
  if (!CMath::IsFinite(mY)) {
    return false;
  }
  return MagSquared() >= skMinNormalizableMagnitude * skMinNormalizableMagnitude;
}

float CVector2f::NormalizeWithMagnitude() {
  float magnitude = Magnitude();
  *this /= magnitude;
  return magnitude;
}

float CVector2f::NormalizeOrZeroWithMagnitude() {
  if (!IsNormalizable()) {
    *this = CVector2f(0.f, 0.f);
    return 0.f;
  }
  return NormalizeWithMagnitude();
}

CVector2f& CVector2f::operator*=(float s) {
  mX *= s;
  mY *= s;
  return *this;
}

CVector2f& CVector2f::operator/=(float s) {
  float inv = 1.f / s;
  mX *= inv;
  mY *= inv;
  return *this;
}

CVector2f CVector2f::AsNormalized() const { return *this / Magnitude(); }

CVector2f CVector2f::AsNormalizedOrZero() const {
  if (!IsNormalizable()) {
    return CVector2f(0.f, 0.f);
  }
  return AsNormalized();
}

int CVector2f::GetLargestMagnitudeDim() const {
  return __builtin_fabsf(mX) >= __builtin_fabsf(mY) ? 0 : 1;
}

int CVector2f::GetSmallestMagnitudeDim() const {
  return __builtin_fabsf(mX) <= __builtin_fabsf(mY) ? 0 : 1;
}

float CVector2f::GetAngleDiff(const CVector2f& a, const CVector2f& b) {
  float magA = a.Magnitude();
  float magB = b.Magnitude();
  if (magA > __FLT_EPSILON__ && magB > __FLT_EPSILON__) {
    float cosAngle = Dot(a, b) / (magA * magB);
    return float(acos(CMath::Clamp< float >(-1.f, cosAngle, 1.f)));
  }
  return 0.f;
}

bool CVector2f::IsAngleBetweenLessThan(const CVector2f& a, const CVector2f& b,
                                       const CRelAngle& angle) {
  if (angle.AsRadians() > CMath::skPi) {
    return true;
  }
  return IsAngleBetweenLessThanUsingCos(a, b, CMath::FastCosR(angle.AsRadians()));
}

bool CVector2f::IsAngleBetweenLessThanUsingCos(const CVector2f& a, const CVector2f& b,
                                               float cosAngle) {
  return CMath::SignedSquare(Dot(a, b)) >
         CMath::SignedSquare(cosAngle) * a.MagSquared() * b.MagSquared();
}

bool operator==(const CVector2f& a, const CVector2f& b) {
  return a.GetX() == b.GetX() && a.GetY() == b.GetY();
}

CVector2f operator*(const CVector2f& a, const float& s) {
  return CVector2f(a.GetX() * s, a.GetY() * s);
}

CVector2f operator*(const float& s, const CVector2f& a) {
  return CVector2f(a.GetX() * s, a.GetY() * s);
}

CVector2f operator/(const CVector2f& a, const float& s) {
  float inv = 1.f / s;
  return CVector2f(a.GetX() * inv, a.GetY() * inv);
}
