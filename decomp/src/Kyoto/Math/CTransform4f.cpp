#include "Kyoto/Math/CTransform4f.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CScale3f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

#include "Simd.hpp"
#include "libm.h"

const CTransform4f CTransform4f::skIdentity(1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 1.f,
                                            0.f);

static const float kMinDeterminant = 7.450581e-09f;
static const float kScaleTolerance = 0.0001f;

static inline bool IsFinite(float v) {
  return (~__builtin_bit_cast(uint, v) & 0x7f800000) != 0;
}

CTransform4f CTransform4f::LookAt(const CVector3f& eye, const CVector3f& target,
                                  const CVector3f& up, float epsilon) {
  CVector3f dir = target - eye;
  if (dir.IsNormalizable()) {
    dir.Normalize();
  } else {
    dir = CVector3f::skForwardVector;
  }

  const float dot =
      CMath::FastMin(CMath::FastMax(-1.f, CVector3f::Dot(up, dir)), 1.f);
  CVector3f newUp = up - dir * dot;
  if (newUp.Magnitude() <= epsilon) {
    newUp = CVector3f::skUpVector - dir * dir.GetY();
    if (newUp.Magnitude() <= epsilon) {
      newUp = CVector3f::skForwardVector - dir * dir.GetZ();
    }
  }
  newUp = newUp * (1.f / newUp.Magnitude());
  return FromColumns(-CVector3f::Cross(dir, newUp), newUp, dir, eye);
}

// Crosses the direction with the axis it is furthest from.
CTransform4f CTransform4f::MakeRotationsBasedOnDir(const CUnitVector3f& dir) {
  const float x = __builtin_fabsf(dir.GetX());
  const float y = __builtin_fabsf(dir.GetY());
  const float z = __builtin_fabsf(dir.GetZ());
  const int axis = y < x ? (z < y ? 2 : 1) : (z < x ? 2 : 0);
  float axisVector[3] = {CVector3f::skZeroVector.GetX(), CVector3f::skZeroVector.GetY(),
                         CVector3f::skZeroVector.GetZ()};
  axisVector[axis] = 1.f;
  const CUnitVector3f right(
      CVector3f::Cross(dir, CVector3f(axisVector[0], axisVector[1], axisVector[2])));
  return FromColumns(-right, CVector3f::Cross(right, dir), dir, CVector3f::skZeroVector);
}

bool CTransform4f::CanMakeUpright() const { return CVector2f(m[0][2], m[2][2]).IsNormalizable(); }

void CTransform4f::MakeUpright() {
  const CVector3f flat(m[0][2], 0.f, m[2][2]);
  if (flat.IsNormalizable()) {
    const CVector3f forward = flat.AsNormalized();
    SetColumn(2, forward);
    SetColumn(0, -CVector3f::Cross(forward, CVector3f::skUpVector));
    SetColumn(1, CVector3f::skUpVector);
  }
}

CTransform4f CTransform4f::Shearing(float xy, float xz, float yx, float yz, float zx, float zy) {
  return CTransform4f(1.f, xy, xz, 0.f, yx, 1.f, yz, 0.f, zx, zy, 1.f, 0.f);
}

CTransform4f CTransform4f::RotateX(const CRelAngle& angle) {
  const float s = sinf(angle.AsRadians());
  const float c = cosf(angle.AsRadians());
  return CTransform4f(1.f, 0.f, 0.f, 0.f, 0.f, c, -s, 0.f, 0.f, s, c, 0.f);
}

CTransform4f CTransform4f::RotateY(const CRelAngle& angle) {
  const float s = sinf(angle.AsRadians());
  const float c = cosf(angle.AsRadians());
  return CTransform4f(c, 0.f, s, 0.f, 0.f, 1.f, 0.f, 0.f, -s, 0.f, c, 0.f);
}

CTransform4f CTransform4f::RotateZ(const CRelAngle& angle) {
  const float s = sinf(angle.AsRadians());
  const float c = cosf(angle.AsRadians());
  return CTransform4f(c, -s, 0.f, 0.f, s, c, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f);
}

CTransform4f CTransform4f::RotateAxisAngle(const CUnitVector3f& axis, const CRelAngle& angle) {
  const float s = sinf(angle.AsRadians());
  const float c = cosf(angle.AsRadians());
  const float x = axis.GetX();
  const float y = axis.GetY();
  const float z = axis.GetZ();
  const float t = 1.f - c;
  const float tx = t * x;
  const float ty = t * y;
  const float tz = t * z;
  return CTransform4f(c + x * tx, tx * y - s * z, s * y + tx * z, 0.f, //
                      tx * y + s * z, c + y * ty, ty * z - s * x, 0.f, //
                      tx * z - s * y, s * x + ty * z, c + z * tz, 0.f);
}

CTransform4f CTransform4f::RotateZYXTranslate(const CRelAngle& z, const CRelAngle& y,
                                              const CRelAngle& x, const CVector3f& translation) {
  const float cx = cosf(x.AsRadians());
  const float sx = sinf(x.AsRadians());
  const float cy = cosf(y.AsRadians());
  const float sy = sinf(y.AsRadians());
  const float cz = cosf(z.AsRadians());
  const float sz = sinf(z.AsRadians());
  return CTransform4f(cy * cz, sx * sy * cz - cx * sz, cx * sy * cz + sx * sz, translation.GetX(), //
                      cy * sz, cx * cz + sx * sy * sz, cx * sy * sz - sx * cz, translation.GetY(), //
                      -sy, sx * cy, cx * cy, translation.GetZ());
}

void CTransform4f::RotateLocalX(const CRelAngle& angle) {
  const float s = sinf(angle.AsRadians());
  const float c = cosf(angle.AsRadians());
  const CVector3f up = GetColumn(1);
  const CVector3f forward = GetColumn(2);
  SetColumn(1, forward * s + up * c);
  SetColumn(2, forward * c - up * s);
}

void CTransform4f::RotateLocalY(const CRelAngle& angle) {
  const float s = sinf(angle.AsRadians());
  const float c = cosf(angle.AsRadians());
  const CVector3f left = GetColumn(0);
  const CVector3f forward = GetColumn(2);
  SetColumn(0, left * c - forward * s);
  SetColumn(2, left * s + forward * c);
}

void CTransform4f::RotateLocalZ(const CRelAngle& angle) {
  const float s = sinf(angle.AsRadians());
  const float c = cosf(angle.AsRadians());
  const CVector3f left = GetColumn(0);
  const CVector3f up = GetColumn(1);
  SetColumn(0, left * c + up * s);
  SetColumn(1, up * c - left * s);
}

void CTransform4f::LeftScaleSelfBy(const CVector3f& scale) {
  const float x = scale.GetX();
  const float y = scale.GetY();
  const float z = scale.GetZ();
  *this = CTransform4f(x * m[0][0], x * m[0][1], x * m[0][2], x * m[0][3], //
                       y * m[1][0], y * m[1][1], y * m[1][2], y * m[1][3], //
                       z * m[2][0], z * m[2][1], z * m[2][2], z * m[2][3]);
}

CTransform4f CTransform4f::AsTranslated(const CVector3f& offset) const {
  CTransform4f result = *this;
  result.SetColumn(3, offset + result.GetColumn(3));
  return result;
}

void CTransform4f::Orthonormalize() {
  const CVector3f right = (-GetColumn(0)).AsNormalized();
  const CVector3f up = CVector3f::Cross(right, GetColumn(2)).AsNormalized();
  SetColumn(0, -right);
  SetColumn(1, up);
  SetColumn(2, CVector3f::Cross(up, right));
}

CTransform4f CTransform4f::AsOrthonormalized() const {
  CTransform4f result = *this;
  result.Orthonormalize();
  return result;
}

CTransform4f::CTransform4f(CInputStream& in) {
  for (int row = 0; row < 3; ++row) {
    for (int column = 0; column < 4; ++column) {
      m[row][column] = in.ReadReal32();
    }
  }
}

CTransform4f::CTransform4f(const CMatrix3f& rotation, const CVector3f& translation)
: m{{rotation.Get(0, 0), rotation.Get(0, 1), rotation.Get(0, 2), translation.GetX()},
    {rotation.Get(1, 0), rotation.Get(1, 1), rotation.Get(1, 2), translation.GetY()},
    {rotation.Get(2, 0), rotation.Get(2, 1), rotation.Get(2, 2), translation.GetZ()}} {}

void CTransform4f::PutTo(COutputStream& out) const {
  for (int row = 0; row < 3; ++row) {
    for (int column = 0; column < 4; ++column) {
      out.WriteReal32(m[row][column]);
    }
  }
}

CTransform4f CTransform4f::Scale(float scale) { return Scale(scale, scale, scale); }

CTransform4f CTransform4f::Scale(float x, float y, float z) {
  return CTransform4f(x, 0.f, 0.f, 0.f, 0.f, y, 0.f, 0.f, 0.f, 0.f, z, 0.f);
}

CTransform4f CTransform4f::Scale(const CVector3f& scale) {
  return Scale(scale.GetX(), scale.GetY(), scale.GetZ());
}

CTransform4f CTransform4f::Scale(const CScale3f& scale) {
  return Scale(scale.GetX(), scale.GetY(), scale.GetZ());
}

CTransform4f CTransform4f::Translate(float x, float y, float z) {
  return CTransform4f(1.f, 0.f, 0.f, x, 0.f, 1.f, 0.f, y, 0.f, 0.f, 1.f, z);
}

CTransform4f CTransform4f::Translate(const CVector3f& translation) {
  return Translate(translation.GetX(), translation.GetY(), translation.GetZ());
}

CMatrix3f CTransform4f::BuildMatrix3f() const {
  return CMatrix3f(m[0][0], m[0][1], m[0][2], m[1][0], m[1][1], m[1][2], m[2][0], m[2][1],
                   m[2][2]);
}

// Multiplies the rotations and adds the translations.
CTransform4f CTransform4f::MultiplyIgnoreTranslation(const CTransform4f& other) const {
  CTransform4f result;
  for (int row = 0; row < 3; ++row) {
    for (int column = 0; column < 3; ++column) {
      result.m[row][column] = m[row][0] * other.m[0][column] + m[row][1] * other.m[1][column] +
                              m[row][2] * other.m[2][column];
    }
    result.m[row][3] = m[row][3] + other.m[row][3];
  }
  return result;
}

// Multiplies the rotations and keeps this translation.
CTransform4f CTransform4f::MultiplyRotation(const CTransform4f& other) const {
  CTransform4f result;
  for (int row = 0; row < 3; ++row) {
    for (int column = 0; column < 3; ++column) {
      result.m[row][column] = m[row][0] * other.m[0][column] + m[row][1] * other.m[1][column] +
                              m[row][2] * other.m[2][column];
    }
    result.m[row][3] = m[row][3];
  }
  return result;
}

CVector3f CTransform4f::ExtractAxisScale() const {
  const float x = CMath::SqrtF(GetColumn(0).MagSquared());
  const float y = CMath::SqrtF(GetColumn(1).MagSquared());
  const float z = CMath::SqrtF(GetColumn(2).MagSquared());
  return CVector3f(x, y, z);
}

CVector3f CTransform4f::ExtractAndRemoveAxisScale() {
  const CVector3f scale = ExtractAxisScale();
  SetColumn(0, GetColumn(0) * (1.f / scale.GetX()));
  SetColumn(1, GetColumn(1) * (1.f / scale.GetY()));
  SetColumn(2, GetColumn(2) * (1.f / scale.GetZ()));
  return scale;
}

void CTransform4f::ScaleBy(float scale) {
  for (int row = 0; row < 3; ++row) {
    m[row][0] *= scale;
    m[row][1] *= scale;
    m[row][2] *= scale;
  }
}

CTransform4f CTransform4f::FromColumns(const CVector3f& c0, const CVector3f& c1,
                                       const CVector3f& c2, const CVector3f& c3) {
  return CTransform4f(c0.GetX(), c1.GetX(), c2.GetX(), c3.GetX(), //
                      c0.GetY(), c1.GetY(), c2.GetY(), c3.GetY(), //
                      c0.GetZ(), c1.GetZ(), c2.GetZ(), c3.GetZ());
}

CTransform4f CTransform4f::FromRows(const CVector3f& r0, const CVector3f& r1, const CVector3f& r2,
                                    const CVector3f& translation) {
  return CTransform4f(r0.GetX(), r0.GetY(), r0.GetZ(), translation.GetX(), //
                      r1.GetX(), r1.GetY(), r1.GetZ(), translation.GetY(), //
                      r2.GetX(), r2.GetY(), r2.GetZ(), translation.GetZ());
}

CTransform4f CTransform4f::From4x4(const CMatrix4f& matrix) {
  return CTransform4f(matrix.Get(0, 0), matrix.Get(0, 1), matrix.Get(0, 2), matrix.Get(0, 3), //
                      matrix.Get(1, 0), matrix.Get(1, 1), matrix.Get(1, 2), matrix.Get(1, 3), //
                      matrix.Get(2, 0), matrix.Get(2, 1), matrix.Get(2, 2), matrix.Get(2, 3));
}

// Only right without scale: transposes the rotation.
CTransform4f CTransform4f::GetQuickInverse() const {
  return CTransform4f(
      m[0][0], m[1][0], m[2][0], m[0][0] * -m[0][3] - m[1][0] * m[1][3] - m[2][0] * m[2][3], //
      m[0][1], m[1][1], m[2][1], m[0][1] * -m[0][3] - m[1][1] * m[1][3] - m[2][1] * m[2][3], //
      m[0][2], m[1][2], m[2][2], m[0][2] * -m[0][3] - m[1][2] * m[1][3] - m[2][2] * m[2][3]);
}

CTransform4f CTransform4f::GetTranspose() const {
  return CTransform4f(m[0][0], m[1][0], m[2][0], 0.f, //
                      m[0][1], m[1][1], m[2][1], 0.f, //
                      m[0][2], m[1][2], m[2][2], 0.f);
}

CTransform4f CTransform4f::GetInverseTranspose() const {
  const float c00 = m[1][1] * m[2][2] - m[1][2] * m[2][1];
  const float c01 = m[1][2] * m[2][0] - m[2][2] * m[1][0];
  const float c02 = m[2][1] * m[1][0] - m[1][1] * m[2][0];
  const float determinant = m[0][0] * c00 + m[0][1] * c01 + m[0][2] * c02;
  if (__builtin_fabsf(determinant) <= kMinDeterminant) {
    return GetInverseTranspose_Fallback();
  }

  const float inverse = 1.f / determinant;
  return CTransform4f(c00 * inverse, c01 * inverse, c02 * inverse, 0.f, //
                      (m[2][1] * m[0][2] - m[2][2] * m[0][1]) * inverse,
                      (m[0][0] * m[2][2] - m[2][0] * m[0][2]) * inverse,
                      (m[0][1] * m[2][0] - m[0][0] * m[2][1]) * inverse, 0.f, //
                      (m[1][2] * m[0][1] - m[1][1] * m[0][2]) * inverse,
                      (m[1][0] * m[0][2] - m[0][0] * m[1][2]) * inverse,
                      (m[0][0] * m[1][1] - m[0][1] * m[1][0]) * inverse, 0.f);
}

float CTransform4f::GetDeterminant() const {
  return m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1]) +
         m[0][1] * (m[1][2] * m[2][0] - m[2][2] * m[1][0]) +
         m[0][2] * (m[2][1] * m[1][0] - m[1][1] * m[2][0]);
}

CTransform4f CTransform4f::GetInverseTranspose_Fallback() const { return skIdentity; }

CTransform4f CTransform4f::GetRotation() const {
  return CTransform4f(m[0][0], m[0][1], m[0][2], 0.f, //
                      m[1][0], m[1][1], m[1][2], 0.f, //
                      m[2][0], m[2][1], m[2][2], 0.f);
}

CTransform4f CTransform4f::WithTranslation(const CVector3f& translation) const {
  CTransform4f result = *this;
  result.SetColumn(3, translation);
  return result;
}

void CTransform4f::SetRotation(const CMatrix3f& rotation) {
  for (int row = 0; row < 3; ++row) {
    for (int column = 0; column < 3; ++column) {
      m[row][column] = rotation.Get(row, column);
    }
  }
}

void CTransform4f::SetRotation(const CTransform4f& rotation) {
  for (int row = 0; row < 3; ++row) {
    for (int column = 0; column < 3; ++column) {
      m[row][column] = rotation.m[row][column];
    }
  }
}

bool CTransform4f::IsInvertible() const {
  return __builtin_fabsf(GetDeterminant()) > kMinDeterminant;
}

// Takes its results as const, like the game's symbol.
void CTransform4f::TransformCVector3fArray(const CTransform4f* xf, const CVector3f* in,
                                           const CVector3f* out, int count) {
  if (count == 0) {
    return;
  }
  const CTransform4f local = *xf;
  CVector3f* result = const_cast< CVector3f* >(out);
  int i = 0;
  do {
    const float x = in->GetX();
    const float y = in->GetY();
    const float z = in->GetZ();
    ++in;
    *result++ = CVector3f(
        local.m[0][3] + (local.m[0][0] * x + local.m[0][1] * y + local.m[0][2] * z),
        local.m[1][3] + (local.m[1][0] * x + local.m[1][1] * y + local.m[1][2] * z),
        local.m[2][3] + (local.m[2][0] * x + local.m[2][1] * y + local.m[2][2] * z));
  } while (++i < count);
}

bool CTransform4f::HasScale() const {
  for (int row = 0; row < 3; ++row) {
    const float magSquared =
        m[row][0] * m[row][0] + m[row][1] * m[row][1] + m[row][2] * m[row][2];
    if (__builtin_fabsf(magSquared - 1.f) >= kScaleTolerance) {
      return true;
    }
  }
  return false;
}

CTransform4f CTransform4f::GetInverse_Fallback() const { return skIdentity; }

bool CTransform4f::IsValid() const {
  for (int row = 0; row < 3; ++row) {
    for (int column = 0; column < 4; ++column) {
      if (!IsFinite(m[row][column])) {
        return false;
      }
    }
  }
  return true;
}

void CTransform4f::GetInverse(CTransform4f* out, const CTransform4f& in) {
  const float c00 = in.m[1][1] * in.m[2][2] - in.m[1][2] * in.m[2][1];
  const float c01 = in.m[1][2] * in.m[2][0] - in.m[1][0] * in.m[2][2];
  const float c02 = in.m[1][0] * in.m[2][1] - in.m[1][1] * in.m[2][0];
  const float c10 = in.m[0][2] * in.m[2][1] - in.m[0][1] * in.m[2][2];
  const float c11 = in.m[0][0] * in.m[2][2] - in.m[0][2] * in.m[2][0];
  const float c12 = in.m[0][1] * in.m[2][0] - in.m[0][0] * in.m[2][1];
  const float c20 = in.m[0][1] * in.m[1][2] - in.m[0][2] * in.m[1][1];
  const float c21 = in.m[0][2] * in.m[1][0] - in.m[0][0] * in.m[1][2];
  const float c22 = in.m[0][0] * in.m[1][1] - in.m[0][1] * in.m[1][0];
  const float inverse = 1.f / (in.m[0][0] * c00 + in.m[0][1] * c01 + in.m[0][2] * c02);

  out->m[0][0] = c00 * inverse;
  out->m[0][1] = c10 * inverse;
  out->m[0][2] = c20 * inverse;
  out->m[1][0] = c01 * inverse;
  out->m[1][1] = c11 * inverse;
  out->m[1][2] = c21 * inverse;
  out->m[2][0] = c02 * inverse;
  out->m[2][1] = c12 * inverse;
  out->m[2][2] = c22 * inverse;

  const float x = in.m[0][3];
  const float y = -in.m[1][3];
  const float z = in.m[2][3];
  const float outX = out->m[0][1] * y - out->m[0][0] * x - out->m[0][2] * z;
  const float outY = out->m[1][1] * y - out->m[1][0] * x - out->m[1][2] * z;
  const float outZ = out->m[2][1] * y - out->m[2][0] * x - out->m[2][2] * z;
  out->m[0][3] = outX;
  out->m[1][3] = outY;
  out->m[2][3] = outZ;
}

CVector3f CTransform4f::Rotate(const CVector3f& v) const {
  return CVector3f(m[0][0] * v.GetX() + m[0][1] * v.GetY() + m[0][2] * v.GetZ(),
                   m[1][0] * v.GetX() + m[1][1] * v.GetY() + m[1][2] * v.GetZ(),
                   m[2][0] * v.GetX() + m[2][1] * v.GetY() + m[2][2] * v.GetZ());
}

CVector3f CTransform4f::TransposeRotate(const CVector3f& v) const {
  return CVector3f(m[0][0] * v.GetX() + m[1][0] * v.GetY() + m[2][0] * v.GetZ(),
                   m[0][1] * v.GetX() + m[1][1] * v.GetY() + m[2][1] * v.GetZ(),
                   m[0][2] * v.GetX() + m[1][2] * v.GetY() + m[2][2] * v.GetZ());
}

CTransform4f CTransform4f::GetInverse() const {
  const float m00 = m[0][0], m01 = m[0][1], m02 = m[0][2], m03 = m[0][3];
  const float m10 = m[1][0], m11 = m[1][1], m12 = m[1][2], m13 = m[1][3];
  const float m20 = m[2][0], m21 = m[2][1], m22 = m[2][2], m23 = m[2][3];
  const float inverse = 1.f / GetDeterminant();
  return CTransform4f((m11 * m22 - m12 * m21) * inverse, (m02 * m21 - m01 * m22) * inverse,
                      (m01 * m12 - m02 * m11) * inverse,
                      (m01 * m13 * m22 - m01 * m12 * m23 + m02 * m11 * m23 - m03 * m11 * m22 -
                       m02 * m21 * m13 + m03 * m21 * m12) * inverse,
                      (m12 * m20 - m10 * m22) * inverse, (m00 * m22 - m02 * m20) * inverse,
                      (m02 * m10 - m00 * m12) * inverse,
                      (m00 * m12 * m23 - m00 * m13 * m22 - m02 * m10 * m23 + m03 * m10 * m22 +
                       m02 * m20 * m13 - m03 * m20 * m12) * inverse,
                      (m10 * m21 - m11 * m20) * inverse, (m01 * m20 - m00 * m21) * inverse,
                      (m00 * m11 - m01 * m10) * inverse,
                      (m00 * m13 * m21 - m00 * m11 * m23 + m01 * m10 * m23 - m03 * m10 * m21 -
                       m01 * m20 * m13 + m03 * m20 * m11) * inverse);
}

// Scales and turns texture coordinates around the texture's center.
CTransform4f CTransform4f::TextureTransform(float offsetU, float offsetV, float scaleU,
                                            float scaleV, float angle) {
  const float s = sinf(angle);
  const float c = cosf(angle);
  const float u = offsetU - 0.5f;
  const float v = offsetV - 0.5f;
  return CTransform4f(c * scaleU, -s * scaleV, 0.f, (u * c - v * s) + 0.5f, //
                      s * scaleU, c * scaleV, 0.f, (u * s + v * c) + 0.5f,  //
                      0.f, 0.f, 1.f, 0.f);
}

void CTransform4f::TextureTransform2x4(float* out, float offsetU, float offsetV, float scaleU,
                                       float scaleV, float angle) {
  const float s = sinf(angle);
  const float c = cosf(angle);
  const float u = offsetU - 0.5f;
  const float v = offsetV - 0.5f;
  out[0] = c * scaleU;
  out[1] = -s * scaleV;
  out[2] = 0.f;
  out[3] = (u * c - v * s) + 0.5f;
  out[4] = s * scaleU;
  out[5] = c * scaleV;
  out[6] = 0.f;
  out[7] = (u * s + v * c) + 0.5f;
}

CVector3f CTransform4f::operator*(const CVector3f& v) const {
  const float32x4_t row0 = vld1q_f32(m[0]);
  const float32x4_t row1 = vld1q_f32(m[1]);
  const float32x4_t row2 = vld1q_f32(m[2]);
  const float32x4_t row3 = vdupq_n_f32(0.f);
  const float32x4_t low02 = vzip1q_f32(row0, row2);
  const float32x4_t high02 = vzip2q_f32(row0, row2);
  const float32x4_t low13 = vzip1q_f32(row1, row3);
  const float32x4_t high13 = vzip2q_f32(row1, row3);
  const float32x2_t xy = vld1_f32(v.GetPtr());
  const float32x2_t z = vcreate_f32(*reinterpret_cast< const uint* >(v.GetPtr() + 2));
  float32x4_t sum = vmulq_lane_f32(vzip1q_f32(low02, low13), xy, 0);
  sum = vfmaq_lane_f32(sum, vzip2q_f32(low02, low13), xy, 1);
  sum = vfmaq_lane_f32(sum, vzip1q_f32(high02, high13), z, 0);
  sum = vaddq_f32(vzip2q_f32(high02, high13), sum);
  return CVector3f(vgetq_lane_f32(sum, 0), vgetq_lane_f32(sum, 1), vgetq_lane_f32(sum, 2));
}

static inline float32x4_t MultiplyRow(float32x4_t row, const float32x4_t* other) {
  const float32x4_t translation = vsetq_lane_f32(vgetq_lane_f32(row, 3), vdupq_n_f32(0.f), 3);
  float32x4_t sum = vmulq_laneq_f32(other[0], row, 0);
  sum = vfmaq_laneq_f32(sum, other[1], row, 1);
  sum = vfmaq_laneq_f32(sum, other[2], row, 2);
  return vaddq_f32(translation, sum);
}

CTransform4f CTransform4f::operator*(const CTransform4f& other) const {
  const float32x4_t rows[3] = {vld1q_f32(other.m[0]), vld1q_f32(other.m[1]),
                               vld1q_f32(other.m[2])};
  const float32x4_t row0 = MultiplyRow(vld1q_f32(m[0]), rows);
  const float32x4_t row1 = MultiplyRow(vld1q_f32(m[1]), rows);
  const float32x4_t row2 = MultiplyRow(vld1q_f32(m[2]), rows);
  CTransform4f result;
  vst1q_f32(result.m[0], row0);
  vst1q_f32(result.m[1], row1);
  vst1q_f32(result.m[2], row2);
  return result;
}

CVector3f CTransform4f::GetTranslation() const { return GetColumn(3); }

CVector3f CTransform4f::TransposeMultiply(const CVector3f& v) const {
  return TransposeRotate(v - GetTranslation());
}

bool operator==(const CTransform4f& a, const CTransform4f& b) {
  return a.Get(0, 0) == b.Get(0, 0) && a.Get(0, 1) == b.Get(0, 1) && a.Get(0, 2) == b.Get(0, 2) && a.Get(0, 3) == b.Get(0, 3) &&
         a.Get(1, 0) == b.Get(1, 0) && a.Get(1, 1) == b.Get(1, 1) && a.Get(1, 2) == b.Get(1, 2) && a.Get(1, 3) == b.Get(1, 3) &&
         a.Get(2, 0) == b.Get(2, 0) && a.Get(2, 1) == b.Get(2, 1) && a.Get(2, 2) == b.Get(2, 2) && a.Get(2, 3) == b.Get(2, 3);
}

namespace NTransform4f {
void Mul(CTransform4f& out, const CTransform4f& a, const CTransform4f& b) { out = a * b; }
} // namespace NTransform4f
