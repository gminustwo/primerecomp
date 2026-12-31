#include "Kyoto/Math/CVector2d.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector2f.hpp"

const CVector2d CVector2d::skZeroVector(0.0, 0.0);

CVector2d& CVector2d::Normalize() { return *this /= Magnitude(); }

double CVector2d::Magnitude() const { return CMath::SqrtD(MagSquared()); }

CVector2d& CVector2d::NormalizeOrZero() {
  if (!IsNormalizable()) {
    *this = CVector2d(0.0, 0.0);
    return *this;
  }
  return Normalize();
}

bool CVector2d::IsNormalizable() const {
  if (!CMath::IsFinite(mX)) {
    return false;
  }
  if (!CMath::IsFinite(mY)) {
    return false;
  }
  return MagSquared() >=
         CVector2f::skMinNormalizableMagnitude * CVector2f::skMinNormalizableMagnitude;
}

double CVector2d::NormalizeWithMagnitude() {
  double magnitude = Magnitude();
  *this /= magnitude;
  return magnitude;
}

double CVector2d::NormalizeOrZeroWithMagnitude() {
  if (!IsNormalizable()) {
    *this = CVector2d(0.0, 0.0);
    return 0.0;
  }
  return NormalizeWithMagnitude();
}

CVector2d& CVector2d::operator*=(double s) {
  mX *= s;
  mY *= s;
  return *this;
}

CVector2d& CVector2d::operator/=(double s) {
  double inv = 1.0 / s;
  mX *= inv;
  mY *= inv;
  return *this;
}

CVector2d CVector2d::AsNormalized() const { return *this / Magnitude(); }

CVector2d CVector2d::AsNormalizedOrZero() const {
  if (!IsNormalizable()) {
    return CVector2d(0.0, 0.0);
  }
  return AsNormalized();
}

int CVector2d::GetLargestMagnitudeDim() const {
  return __builtin_fabs(mX) >= __builtin_fabs(mY) ? 0 : 1;
}

int CVector2d::GetSmallestMagnitudeDim() const {
  return __builtin_fabs(mX) <= __builtin_fabs(mY) ? 0 : 1;
}

bool operator==(const CVector2d& a, const CVector2d& b) {
  return a.GetX() == b.GetX() && a.GetY() == b.GetY();
}

CVector2d operator*(const CVector2d& a, const double& s) {
  return CVector2d(a.GetX() * s, a.GetY() * s);
}

CVector2d operator*(const double& s, const CVector2d& a) {
  return CVector2d(a.GetX() * s, a.GetY() * s);
}

CVector2d operator/(const CVector2d& a, const double& s) {
  double inv = 1.0 / s;
  return CVector2d(a.GetX() * inv, a.GetY() * inv);
}
