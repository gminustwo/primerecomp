#include "Kyoto/Math/CVector3d.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector2d.hpp"
#include "Kyoto/Math/CVector3f.hpp"

const CVector3d CVector3d::skZeroVector(0.0, 0.0, 0.0);
const CVector3d CVector3d::skUpVector(0.0, 1.0, 0.0);
const CVector3d CVector3d::skDownVector(0.0, -1.0, 0.0);
const CVector3d CVector3d::skLeftVector(1.0, 0.0, 0.0);
const CVector3d CVector3d::skRightVector(-1.0, 0.0, 0.0);
const CVector3d CVector3d::skForwardVector(0.0, 0.0, 1.0);
const CVector3d CVector3d::skBackVector(0.0, 0.0, -1.0);
const CVector3d CVector3d::skOneVector(1.0, 1.0, 1.0);

CVector3d::CVector3d(const CVector3f& v) : mX(v.GetX()), mY(v.GetY()), mZ(v.GetZ()) {}

CVector3d& CVector3d::Normalize() {
  *this = AsNormalized();
  return *this;
}

CVector3d& CVector3d::operator+=(const CVector3d& other) {
  mX += other.mX;
  mY += other.mY;
  mZ += other.mZ;
  return *this;
}

CVector3d& CVector3d::operator-=(const CVector3d& other) {
  mX -= other.mX;
  mY -= other.mY;
  mZ -= other.mZ;
  return *this;
}

CVector3d& CVector3d::operator*=(double s) {
  mX *= s;
  mY *= s;
  mZ *= s;
  return *this;
}

CVector3d& CVector3d::operator/=(double s) { return *this *= 1.0 / s; }

double CVector3d::Magnitude() const { return CMath::SqrtD(MagSquared()); }

double CVector3d::MagSquared() const { return mX * mX + mY * mY + mZ * mZ; }

CVector2d CVector3d::DropX() const { return CVector2d(mY, mZ); }

CVector2d CVector3d::DropY() const { return CVector2d(mX, mZ); }

CVector2d CVector3d::DropZ() const { return CVector2d(mX, mY); }

CVector2d CVector3d::DropRight() const { return CVector2d(mY, mZ); }

CVector2d CVector3d::DropForward() const { return CVector2d(mX, mY); }

CVector2d CVector3d::DropUp() const { return CVector2d(mX, mZ); }

CVector3d CVector3d::AsRotated90LeftXY() const { return CVector3d(mY, -mX, mZ); }

CVector3d CVector3d::AsRotated90RightXY() const { return CVector3d(-mY, mX, mZ); }

CVector3d CVector3d::AsReflected(const CVector3d& normal) const {
  return *this - normal * 2.0 * Dot(normal, *this);
}

CVector3d operator+(const CVector3d& a, const CVector3d& b) {
  return CVector3d(a.GetX() + b.GetX(), a.GetY() + b.GetY(), a.GetZ() + b.GetZ());
}

CVector3d operator*(const CVector3d& a, double s) {
  return CVector3d(a.GetX() * s, a.GetY() * s, a.GetZ() * s);
}

double CVector3d::Dot(const CVector3d& a, const CVector3d& b) {
  return a.mX * b.mX + a.mY * b.mY + a.mZ * b.mZ;
}

bool CVector3d::IsNormalizable() const {
  if (!CMath::IsFinite(mX)) {
    return false;
  }
  if (!CMath::IsFinite(mY)) {
    return false;
  }
  if (!CMath::IsFinite(mZ)) {
    return false;
  }
  return MagSquared() >=
         CVector3f::skMinNormalizableMagnitude * CVector3f::skMinNormalizableMagnitude;
}

CVector3d CVector3d::AsNormalizedOrZero() const {
  if (!IsNormalizable()) {
    return CVector3d(0.0, 0.0, 0.0);
  }
  return AsNormalized();
}

CVector3d CVector3d::AsNormalized() const { return *this * CMath::InvSqrtD(MagSquared()); }

CVector3d CVector3d::AsFlatVector() const { return CVector3d(mX, 0.0, mZ); }

CVector3d CVector3d::AsFlatDirection() const { return AsFlatVector().AsNormalizedOrZero(); }

CVector3f CVector3d::AsCVector3f() const { return CVector3f(float(mX), float(mY), float(mZ)); }

CVector3d CVector3d::Cross(const CVector3d& a, const CVector3d& b) {
  return CVector3d(a.mY * b.mZ - a.mZ * b.mY, a.mZ * b.mX - a.mX * b.mZ,
                   a.mX * b.mY - a.mY * b.mX);
}

CVector3d operator-(const CVector3d& a, const CVector3d& b) {
  return CVector3d(a.GetX() - b.GetX(), a.GetY() - b.GetY(), a.GetZ() - b.GetZ());
}

CVector3d operator-(const CVector3d& a) { return CVector3d(-a.GetX(), -a.GetY(), -a.GetZ()); }

bool operator==(const CVector3d& a, const CVector3d& b) {
  return a.GetX() == b.GetX() && a.GetY() == b.GetY() && a.GetZ() == b.GetZ();
}

bool operator!=(const CVector3d& a, const CVector3d& b) {
  return a.GetX() != b.GetX() || a.GetY() != b.GetY() || a.GetZ() != b.GetZ();
}

CVector3d operator*(double s, const CVector3d& a) { return a * s; }

CVector3d operator/(const CVector3d& a, double s) { return a * (1.0 / s); }

bool CVector3d::IsEqu(const CVector3d& other, double epsilon) const {
  return __builtin_fabs(mX - other.mX) <= epsilon && __builtin_fabs(mY - other.mY) <= epsilon &&
         __builtin_fabs(mZ - other.mZ) <= epsilon;
}

bool CVector3d::IsLessThan(const CVector3d& other, double epsilon) const {
  return mX < other.mX + epsilon && mY < other.mY + epsilon && mZ < other.mZ + epsilon;
}

int CVector3d::GetMajorAxis() const {
  double largest = __builtin_fabs(mX);
  int axis = 0;
  if (largest < __builtin_fabs(mY)) {
    largest = __builtin_fabs(mY);
    axis = 1;
  }
  return largest < __builtin_fabs(mZ) ? 2 : axis;
}
