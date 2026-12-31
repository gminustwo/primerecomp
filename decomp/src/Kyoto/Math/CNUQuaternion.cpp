#include "Kyoto/Math/CNUQuaternion.hpp"

#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CQuaternion.hpp"

#include "libm.h"

CNUQuaternion::CNUQuaternion(float w, const CVector3f& imaginary)
: mW(w), mImaginary(imaginary) {}

CNUQuaternion::CNUQuaternion(float w, float x, float y, float z) : mW(w), mImaginary(x, y, z) {}

CNUQuaternion CNUQuaternion::operator*(const CNUQuaternion& rhs) const {
  return CNUQuaternion(mW * rhs.mW - CVector3f::Dot(mImaginary, rhs.mImaginary),
                       mImaginary * rhs.mW + rhs.mImaginary * mW +
                           CVector3f::Cross(mImaginary, rhs.mImaginary));
}

CNUQuaternion& CNUQuaternion::operator+=(const CNUQuaternion& rhs) {
  mW += rhs.mW;
  mImaginary.SetX(mImaginary.GetX() + rhs.mImaginary.GetX());
  mImaginary.SetY(mImaginary.GetY() + rhs.mImaginary.GetY());
  mImaginary.SetZ(mImaginary.GetZ() + rhs.mImaginary.GetZ());
  return *this;
}

CNUQuaternion CNUQuaternion::AsNormalized() const {
  const float scale = CMath::InvSqrtF(mW * mW + mImaginary.MagSquared());
  return CNUQuaternion(scale * mW, mImaginary * scale);
}

CMatrix3f CNUQuaternion::BuildTransform() const {
  const CNUQuaternion unit = AsNormalized();
  const float w = unit.mW;
  const float x = unit.mImaginary.GetX();
  const float y = unit.mImaginary.GetY();
  const float z = unit.mImaginary.GetZ();
  return CMatrix3f(1.f - 2.f * (y * y + z * z), 2.f * (x * y - w * z), 2.f * (x * z + w * y), //
                   2.f * (x * y + w * z), 1.f - 2.f * (x * x + z * z), 2.f * (y * z - w * x), //
                   2.f * (x * z - w * y), 2.f * (y * z + w * x), 1.f - 2.f * (x * x + y * y));
}

CNUQuaternion CNUQuaternion::BuildFromAxisAngle(const CVector3f& axis, float angle) {
  const float half = angle * 0.5f;
  const float w = cosf(half);
  const CVector3f unit = axis.AsNormalized();
  return CNUQuaternion(w, unit * sinf(half));
}

CNUQuaternion CNUQuaternion::BuildFromAxisAngle(const CAxisAngle& axisAngle) {
  CVector3f axis = axisAngle;
  if (axis.IsNormalizable()) {
    const float half = axis.NormalizeWithMagnitude() * 0.5f;
    const float w = cosf(half);
    const float s = sinf(half);
    return CNUQuaternion(w, axis * s);
  }
  return CNUQuaternion(1.f, CVector3f::skZeroVector);
}

CNUQuaternion CNUQuaternion::BuildFromQuaternion(const CQuaternion& quat) {
  return CNUQuaternion(quat.GetScalar(), quat.GetVector());
}

CNUQuaternion CNUQuaternion::BuildFromMatrix3f(const CMatrix3f& matrix) {
  const float m00 = matrix.Get(0, 0);
  const float m11 = matrix.Get(1, 1);
  const float m22 = matrix.Get(2, 2);
  const float trace = m00 + m11 + m22;
  if (trace >= 0.f) {
    const float size = CMath::SqrtF(trace + 1.f);
    const float scale = 0.5f / size;
    return CNUQuaternion(size * 0.5f, scale * (matrix.Get(2, 1) - matrix.Get(1, 2)),
                         scale * (matrix.Get(0, 2) - matrix.Get(2, 0)),
                         scale * (matrix.Get(1, 0) - matrix.Get(0, 1)));
  }

  int axis = 0;
  if (m11 > m00) {
    axis = m22 > m11 ? 2 : 1;
  } else if (m22 > m00) {
    axis = 2;
  }
  switch (axis) {
  case 0: {
    const float size = CMath::SqrtF(m00 - (m11 + m22) + 1.f);
    const float scale = 0.5f / size;
    return CNUQuaternion(scale * (matrix.Get(2, 1) - matrix.Get(1, 2)), size * 0.5f,
                         scale * (matrix.Get(0, 1) + matrix.Get(1, 0)),
                         scale * (matrix.Get(2, 0) + matrix.Get(0, 2)));
  }
  case 1: {
    const float size = CMath::SqrtF(m11 - (m00 + m22) + 1.f);
    const float scale = 0.5f / size;
    return CNUQuaternion(scale * (matrix.Get(0, 2) - matrix.Get(2, 0)),
                         scale * (matrix.Get(0, 1) + matrix.Get(1, 0)), size * 0.5f,
                         scale * (matrix.Get(1, 2) + matrix.Get(2, 1)));
  }
  default: {
    const float size = CMath::SqrtF(m22 - (m00 + m11) + 1.f);
    const float scale = 0.5f / size;
    return CNUQuaternion(scale * (matrix.Get(1, 0) - matrix.Get(0, 1)),
                         scale * (matrix.Get(2, 0) + matrix.Get(0, 2)),
                         scale * (matrix.Get(1, 2) + matrix.Get(2, 1)), size * 0.5f);
  }
  }
}

// Declared in CQuaternion, but built with this file, as on the GameCube.
CQuaternion CQuaternion::FromNUQuaternion(const CNUQuaternion& quat) {
  const CNUQuaternion unit = quat.AsNormalized();
  return CQuaternion(unit.GetScalar(), unit.GetVector());
}

CNUQuaternion operator*(const CNUQuaternion& a, float s) {
  return CNUQuaternion(a.GetScalar() * s, a.GetVector() * s);
}

CNUQuaternion operator*(float s, const CNUQuaternion& a) {
  return CNUQuaternion(a.GetScalar() * s, a.GetVector() * s);
}

CNUQuaternion operator/(const CNUQuaternion& a, float s) { return a * (1.f / s); }

CNUQuaternion operator*(const CVector3f& a, const CNUQuaternion& b) {
  return CNUQuaternion(0.f, a) * b;
}

CNUQuaternion operator+(const CNUQuaternion& a, const CNUQuaternion& b) {
  return CNUQuaternion(a.GetScalar() + b.GetScalar(), a.GetVector() + b.GetVector());
}

CNUQuaternion operator-(const CNUQuaternion& a, const CNUQuaternion& b) {
  return CNUQuaternion(a.GetScalar() - b.GetScalar(), a.GetVector() - b.GetVector());
}
