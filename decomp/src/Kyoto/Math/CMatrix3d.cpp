#include "Kyoto/Math/CMatrix3d.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CQuaternionD.hpp"

#include "libm.h"

const CMatrix3d CMatrix3d::sIdentity(1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0);

CMatrix3d CMatrix3d::operator*(const CMatrix3d& other) const {
  CMatrix3d result;
  MultiplyMatrix(&result, *this, other);
  return result;
}

CMatrix3d CMatrix3d::Inverted() const {
  const double inverse = 1.0 / (m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1]) +
                                m[0][1] * (m[1][2] * m[2][0] - m[2][2] * m[1][0]) +
                                m[0][2] * (m[2][1] * m[1][0] - m[1][1] * m[2][0]));
  return CMatrix3d((m[1][1] * m[2][2] - m[1][2] * m[2][1]) * inverse,
                   -(m[2][2] * m[0][1] - m[2][1] * m[0][2]) * inverse,
                   (m[1][2] * m[0][1] - m[1][1] * m[0][2]) * inverse,
                   -(m[2][2] * m[1][0] - m[1][2] * m[2][0]) * inverse,
                   (m[0][0] * m[2][2] - m[2][0] * m[0][2]) * inverse,
                   -(m[0][0] * m[1][2] - m[1][0] * m[0][2]) * inverse,
                   (m[2][1] * m[1][0] - m[1][1] * m[2][0]) * inverse,
                   -(m[0][0] * m[2][1] - m[0][1] * m[2][0]) * inverse,
                   (m[0][0] * m[1][1] - m[0][1] * m[1][0]) * inverse);
}

CMatrix3f CMatrix3d::AsMatrix3f() const {
  return CMatrix3f(float(m[0][0]), float(m[0][1]), float(m[0][2]), //
                   float(m[1][0]), float(m[1][1]), float(m[1][2]), //
                   float(m[2][0]), float(m[2][1]), float(m[2][2]));
}

CVector3d CMatrix3d::operator*(const CVector3d& v) const {
  return CVector3d(v.GetX() * m[0][0] + v.GetY() * m[0][1] + v.GetZ() * m[0][2],
                   v.GetX() * m[1][0] + v.GetY() * m[1][1] + v.GetZ() * m[1][2],
                   v.GetX() * m[2][0] + v.GetY() * m[2][1] + v.GetZ() * m[2][2]);
}

void CMatrix3d::MultiplyMatrix(CMatrix3d* out, const CMatrix3d& a, const CMatrix3d& b) {
  const CMatrix3d right = b; // out may be one of the two
  for (int row = 0; row < 3; ++row) {
    const double x = a.m[row][0];
    const double y = a.m[row][1];
    const double z = a.m[row][2];
    for (int column = 0; column < 3; ++column) {
      out->m[row][column] = x * right.m[0][column] + y * right.m[1][column] + z * right.m[2][column];
    }
  }
}

void CMatrix3d::ExtractScale(const CMatrix3d& matrix, CMatrix3d* rotation, CVector3d* scale) {
  const CVector3d c0 = matrix.GetColumn(0);
  const CVector3d c1 = matrix.GetColumn(1);
  const CVector3d c2 = matrix.GetColumn(2);
  const double x =
      CMath::InvSqrtD(c0.GetX() * c0.GetX() + c0.GetY() * c0.GetY() + c0.GetZ() * c0.GetZ());
  const double y =
      CMath::InvSqrtD(c1.GetX() * c1.GetX() + c1.GetY() * c1.GetY() + c1.GetZ() * c1.GetZ());
  const double z =
      CMath::InvSqrtD(c2.GetX() * c2.GetX() + c2.GetY() * c2.GetY() + c2.GetZ() * c2.GetZ());
  for (int row = 0; row < 3; ++row) {
    rotation->m[row][0] = x * matrix.m[row][0];
  }
  for (int row = 0; row < 3; ++row) {
    rotation->m[row][1] = y * matrix.m[row][1];
  }
  for (int row = 0; row < 3; ++row) {
    rotation->m[row][2] = z * matrix.m[row][2];
  }
  *scale = CVector3d(1.0 / x, 1.0 / y, 1.0 / z);
}

void CMatrix3d::ExtractScale(const CMatrix3d& matrix, CQuaternionD* rotation, CVector3d* scale) {
  CMatrix3d unscaled;
  ExtractScale(matrix, &unscaled, scale);
  *rotation = CQuaternionD::FromMatrix(unscaled);
}

CMatrix3d CMatrix3d::Orthonormalized() const {
  const CVector3d left = GetColumn(0);
  const CVector3d up = GetColumn(1).AsNormalized();
  const CVector3d forward = CVector3d::Cross(left, up).AsNormalized();
  return FromColumns(CVector3d::Cross(up, forward).AsNormalized(), up, forward);
}

CMatrix3d CMatrix3d::FromColumns(const CVector3d& c0, const CVector3d& c1, const CVector3d& c2) {
  return CMatrix3d(c0.GetX(), c1.GetX(), c2.GetX(), //
                   c0.GetY(), c1.GetY(), c2.GetY(), //
                   c0.GetZ(), c1.GetZ(), c2.GetZ());
}

CMatrix3d CMatrix3d::RotateX(double angle) {
  const double s = sin(angle);
  const double c = cos(angle);
  return CMatrix3d(1.0, 0.0, 0.0, 0.0, c, -s, 0.0, s, c);
}

CMatrix3d CMatrix3d::RotateY(double angle) {
  const double s = sin(angle);
  const double c = cos(angle);
  return CMatrix3d(c, 0.0, s, 0.0, 1.0, 0.0, -s, 0.0, c);
}

CMatrix3d CMatrix3d::RotateZ(double angle) {
  const double s = sin(angle);
  const double c = cos(angle);
  return CMatrix3d(c, -s, 0.0, s, c, 0.0, 0.0, 0.0, 1.0);
}
