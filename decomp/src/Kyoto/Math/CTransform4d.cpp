#include "Kyoto/Math/CTransform4d.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3d.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

#include "libm.h"

const CTransform4d CTransform4d::skIdentity(1.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 0.0, 1.0,
                                            0.0);

static const double kEpsilon = 2.220446049250313e-16;

static inline bool IsFinite(double v) {
  return (~__builtin_bit_cast(ulong, v) & 0x7ff0000000000000ul) != 0;
}

CTransform4d::CTransform4d(CInputStream& in) {
  for (int row = 0; row < 3; ++row) {
    for (int column = 0; column < 4; ++column) {
      m[row][column] = __builtin_bit_cast(double, in.ReadUint64());
    }
  }
}

void CTransform4d::PutTo(COutputStream& out) const {
  for (int row = 0; row < 3; ++row) {
    for (int column = 0; column < 4; ++column) {
      out.WriteUint64(__builtin_bit_cast(ulong, m[row][column]));
    }
  }
}

CTransform4d CTransform4d::Convert(const CTransform4f& xf) {
  return CTransform4d(xf.Get(0, 0), xf.Get(0, 1), xf.Get(0, 2), xf.Get(0, 3), //
                      xf.Get(1, 0), xf.Get(1, 1), xf.Get(1, 2), xf.Get(1, 3), //
                      xf.Get(2, 0), xf.Get(2, 1), xf.Get(2, 2), xf.Get(2, 3));
}

CTransform4f CTransform4d::AsTransform4f() const {
  return CTransform4f(float(m[0][0]), float(m[0][1]), float(m[0][2]), float(m[0][3]), //
                      float(m[1][0]), float(m[1][1]), float(m[1][2]), float(m[1][3]), //
                      float(m[2][0]), float(m[2][1]), float(m[2][2]), float(m[2][3]));
}

CTransform4d CTransform4d::FromColumns(const CVector3d& c0, const CVector3d& c1,
                                       const CVector3d& c2, const CVector3d& c3) {
  return CTransform4d(c0.GetX(), c1.GetX(), c2.GetX(), c3.GetX(), //
                      c0.GetY(), c1.GetY(), c2.GetY(), c3.GetY(), //
                      c0.GetZ(), c1.GetZ(), c2.GetZ(), c3.GetZ());
}

bool CTransform4d::IsValid() const {
  for (int row = 0; row < 3; ++row) {
    for (int column = 0; column < 4; ++column) {
      if (!IsFinite(m[row][column])) {
        return false;
      }
    }
  }
  return true;
}

double CTransform4d::GetDeterminant() const {
  return m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1]) +
         m[0][1] * (m[1][2] * m[2][0] - m[2][2] * m[1][0]) +
         m[0][2] * (m[2][1] * m[1][0] - m[1][1] * m[2][0]);
}

// Unlike CTransform4f's, true when the determinant is not a number.
bool CTransform4d::IsInvertable() const {
  return !(__builtin_fabs(GetDeterminant()) <= kEpsilon);
}

CTransform4d CTransform4d::GetInverse() const {
  if (!IsInvertable()) {
    return GetInverse_Fallback();
  }

  const double m00 = m[0][0], m01 = m[0][1], m02 = m[0][2], m03 = m[0][3];
  const double m10 = m[1][0], m11 = m[1][1], m12 = m[1][2], m13 = m[1][3];
  const double m20 = m[2][0], m21 = m[2][1], m22 = m[2][2], m23 = m[2][3];
  const double inverse = 1.0 / GetDeterminant();
  return CTransform4d((m11 * m22 - m12 * m21) * inverse, (m02 * m21 - m01 * m22) * inverse,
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

CTransform4d CTransform4d::GetInverse_Fallback() const { return skIdentity; }

CTransform4d CTransform4d::Orthonormalized() const {
  const CMatrix3d rotation = CMatrix3d(m[0][0], m[0][1], m[0][2], m[1][0], m[1][1], m[1][2],
                                       m[2][0], m[2][1], m[2][2])
                                 .Orthonormalized();
  return CTransform4d(rotation.Get(0, 0), rotation.Get(0, 1), rotation.Get(0, 2), m[0][3], //
                      rotation.Get(1, 0), rotation.Get(1, 1), rotation.Get(1, 2), m[1][3], //
                      rotation.Get(2, 0), rotation.Get(2, 1), rotation.Get(2, 2), m[2][3]);
}

CVector3d CTransform4d::ExtractAxisScale() const {
  const double x = CMath::SqrtD(m[0][0] * m[0][0] + m[1][0] * m[1][0] + m[2][0] * m[2][0]);
  const double y = CMath::SqrtD(m[0][1] * m[0][1] + m[1][1] * m[1][1] + m[2][1] * m[2][1]);
  const double z = CMath::SqrtD(m[0][2] * m[0][2] + m[1][2] * m[1][2] + m[2][2] * m[2][2]);
  return CVector3d(x, y, z);
}

CVector3d CTransform4d::TransposeRotate(const CVector3d& v) const {
  return CVector3d(m[0][0] * v.GetX() + m[1][0] * v.GetY() + m[2][0] * v.GetZ(),
                   m[0][1] * v.GetX() + m[1][1] * v.GetY() + m[2][1] * v.GetZ(),
                   m[0][2] * v.GetX() + m[1][2] * v.GetY() + m[2][2] * v.GetZ());
}

CTransform4d CTransform4d::operator*(const CTransform4d& other) const {
  CTransform4d result;
  for (int row = 0; row < 3; ++row) {
    for (int column = 0; column < 4; ++column) {
      result.m[row][column] = m[row][0] * other.m[0][column] + m[row][1] * other.m[1][column] +
                              m[row][2] * other.m[2][column];
    }
    result.m[row][3] += m[row][3];
  }
  return result;
}

CTransform4d CTransform4d::RotateX(const CRelAngle& angle) {
  const double s = sinf(angle.AsRadians());
  const double c = cosf(angle.AsRadians());
  return CTransform4d(1.0, 0.0, 0.0, 0.0, 0.0, c, -s, 0.0, 0.0, s, c, 0.0);
}

CTransform4d CTransform4d::RotateY(const CRelAngle& angle) {
  const double s = sinf(angle.AsRadians());
  const double c = cosf(angle.AsRadians());
  return CTransform4d(c, 0.0, s, 0.0, 0.0, 1.0, 0.0, 0.0, -s, 0.0, c, 0.0);
}

CTransform4d CTransform4d::RotateZ(const CRelAngle& angle) {
  const double s = sinf(angle.AsRadians());
  const double c = cosf(angle.AsRadians());
  return CTransform4d(c, -s, 0.0, 0.0, s, c, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);
}

bool operator==(const CTransform4d& a, const CTransform4d& b) {
  return a.Get(0, 0) == b.Get(0, 0) && a.Get(0, 1) == b.Get(0, 1) && a.Get(0, 2) == b.Get(0, 2) && a.Get(0, 3) == b.Get(0, 3) &&
         a.Get(1, 0) == b.Get(1, 0) && a.Get(1, 1) == b.Get(1, 1) && a.Get(1, 2) == b.Get(1, 2) && a.Get(1, 3) == b.Get(1, 3) &&
         a.Get(2, 0) == b.Get(2, 0) && a.Get(2, 1) == b.Get(2, 1) && a.Get(2, 2) == b.Get(2, 2) && a.Get(2, 3) == b.Get(2, 3);
}
