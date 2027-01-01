#include "Kyoto/Math/CMatrix3f.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

#include "libm.h"

const CMatrix3f CMatrix3f::skIdentity(1.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 1.f);

static const float kMaxOrthogonalError = 4.7683716e-07f;
static const int kMaxOrthogonalPasses = 3;

CMatrix3f::CMatrix3f(const CVector3f& row0, const CVector3f& row1, const CVector3f& row2)
: m{{row0.GetX(), row0.GetY(), row0.GetZ()},
    {row1.GetX(), row1.GetY(), row1.GetZ()},
    {row2.GetX(), row2.GetY(), row2.GetZ()}} {}

CMatrix3f::CMatrix3f(const CMatrix3f& matrix, float scale) {
  for (int row = 0; row < 3; ++row) {
    for (int column = 0; column < 3; ++column) {
      m[row][column] = matrix.m[row][column] * scale;
    }
  }
}

CMatrix3f::CMatrix3f(const CMatrix3f& a, float scaleA, const CMatrix3f& b, float scaleB) {
  for (int row = 0; row < 3; ++row) {
    for (int column = 0; column < 3; ++column) {
      m[row][column] = a.m[row][column] * scaleA + b.m[row][column] * scaleB;
    }
  }
}

CMatrix3f::CMatrix3f(CInputStream& in) {
  for (int row = 0; row < 3; ++row) {
    for (int column = 0; column < 3; ++column) {
      m[row][column] = in.ReadReal32();
    }
  }
}

void CMatrix3f::PutTo(COutputStream& out) const {
  for (int row = 0; row < 3; ++row) {
    for (int column = 0; column < 3; ++column) {
      out.WriteReal32(m[row][column]);
    }
  }
}

CMatrix3f CMatrix3f::FromColumns(const CVector3f& c0, const CVector3f& c1, const CVector3f& c2) {
  return CMatrix3f(c0.GetX(), c1.GetX(), c2.GetX(), //
                   c0.GetY(), c1.GetY(), c2.GetY(), //
                   c0.GetZ(), c1.GetZ(), c2.GetZ());
}

CMatrix3f CMatrix3f::RotateX(const CRelAngle& angle) {
  const float s = sinf(angle.AsRadians());
  const float c = cosf(angle.AsRadians());
  return CMatrix3f(1.f, 0.f, 0.f, 0.f, c, -s, 0.f, s, c);
}

CMatrix3f CMatrix3f::RotateY(const CRelAngle& angle) {
  const float s = sinf(angle.AsRadians());
  const float c = cosf(angle.AsRadians());
  return CMatrix3f(c, 0.f, s, 0.f, 1.f, 0.f, -s, 0.f, c);
}

CMatrix3f CMatrix3f::RotateZ(const CRelAngle& angle) {
  const float s = sinf(angle.AsRadians());
  const float c = cosf(angle.AsRadians());
  return CMatrix3f(c, -s, 0.f, s, c, 0.f, 0.f, 0.f, 1.f);
}

CMatrix3f CMatrix3f::Orthonormalized() const {
  const CVector3f up = GetColumn(1).AsNormalized();
  const CVector3f forward = CVector3f::Cross(GetColumn(0), up).AsNormalized();
  return FromColumns(CVector3f::Cross(up, forward), up, forward);
}

CVector3f CMatrix3f::operator*(const CVector3f& v) const {
  return CVector3f(m[0][0] * v.GetX() + m[0][1] * v.GetY() + m[0][2] * v.GetZ(),
                   m[1][0] * v.GetX() + m[1][1] * v.GetY() + m[1][2] * v.GetZ(),
                   m[2][0] * v.GetX() + m[2][1] * v.GetY() + m[2][2] * v.GetZ());
}

CMatrix3f CMatrix3f::operator*(const CMatrix3f& other) const {
  return MultiplyMatrix(*this, other);
}

CVector3f CMatrix3f::TransposeMultiply(const CVector3f& v) const {
  return CVector3f(m[0][0] * v.GetX() + m[1][0] * v.GetY() + m[2][0] * v.GetZ(),
                   m[0][1] * v.GetX() + m[1][1] * v.GetY() + m[2][1] * v.GetZ(),
                   m[0][2] * v.GetX() + m[1][2] * v.GetY() + m[2][2] * v.GetZ());
}

float CMatrix3f::Determinant() const {
  return m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1]) +
         m[0][1] * (m[1][2] * m[2][0] - m[2][2] * m[1][0]) +
         m[0][2] * (m[2][1] * m[1][0] - m[1][1] * m[2][0]);
}

CMatrix3f CMatrix3f::MultiplyMatrix(const CMatrix3f& a, const CMatrix3f& b) {
  CMatrix3f result;
  for (int row = 0; row < 3; ++row) {
    for (int column = 0; column < 3; ++column) {
      result.m[row][column] = a.m[row][0] * b.m[0][column] + a.m[row][1] * b.m[1][column] +
                              a.m[row][2] * b.m[2][column];
    }
  }
  return result;
}

CMatrix3f CMatrix3f::MultiplyMatrix(const CMatrix3f& a, const CTransform4f& b) {
  CMatrix3f result;
  for (int row = 0; row < 3; ++row) {
    for (int column = 0; column < 3; ++column) {
      result.m[row][column] = a.m[row][0] * b.Get(0, column) + a.m[row][1] * b.Get(1, column) +
                              a.m[row][2] * b.Get(2, column);
    }
  }
  return result;
}

// Keeps the two columns closest to a right angle and makes the third from them, a few times over.
void CMatrix3f::FixOrthogonalIfNecessary() {
  static const signed char kNextColumns[] = {0, 1, 2, 0, 1};

  for (int pass = 0; pass < kMaxOrthogonalPasses; ++pass) {
    const float errors[3] = {__builtin_fabsf(CVector3f::Dot(GetColumn(0), GetColumn(1))),
                             __builtin_fabsf(CVector3f::Dot(GetColumn(0), GetColumn(2))),
                             __builtin_fabsf(CVector3f::Dot(GetColumn(1), GetColumn(2)))};
    if (errors[0] + errors[1] + errors[2] <= kMaxOrthogonalError) {
      return;
    }

    const bool secondSmaller = errors[0] > errors[1];
    const float smallest = errors[secondSmaller];
    const int column = smallest > errors[2] ? 0 : (secondSmaller ? 1 : 2);
    const signed char* columns = &kNextColumns[column];
    const CVector3f cross = CVector3f::Cross(GetColumn(columns[1]), GetColumn(columns[2]));
    const CVector3f fixed = cross * CMath::InvSqrtF(cross.MagSquared());
    m[0][columns[0]] = fixed.GetX();
    m[1][columns[0]] = fixed.GetY();
    m[2][columns[0]] = fixed.GetZ();
  }
}

CMatrix3f CMatrix3f::BuildOrthogonal(const CTransform4f& xf) {
  const float x = CMath::InvSqrtF(xf.GetColumn(0).MagSquared());
  const float y = CMath::InvSqrtF(xf.GetColumn(1).MagSquared());
  const float z = CMath::InvSqrtF(xf.GetColumn(2).MagSquared());
  CMatrix3f result =
      FromColumns(xf.GetColumn(0) * x, xf.GetColumn(1) * y, xf.GetColumn(2) * z);
  result.FixOrthogonalIfNecessary();
  return result;
}

void CMatrix3f::ExtractScale(const CMatrix3f& matrix, CMatrix3f* rotation, CVector3f* scale) {
  const float x = CMath::InvSqrtF(matrix.GetColumn(0).MagSquared());
  const float y = CMath::InvSqrtF(matrix.GetColumn(1).MagSquared());
  const float z = CMath::InvSqrtF(matrix.GetColumn(2).MagSquared());
  for (int row = 0; row < 3; ++row) {
    rotation->m[row][0] = matrix.m[row][0] * x;
  }
  for (int row = 0; row < 3; ++row) {
    rotation->m[row][1] = matrix.m[row][1] * y;
  }
  for (int row = 0; row < 3; ++row) {
    rotation->m[row][2] = matrix.m[row][2] * z;
  }
  *scale = CVector3f(1.f / x, 1.f / y, 1.f / z);
}

CMatrix3f& CMatrix3f::operator*=(float scale) {
  for (int row = 0; row < 3; ++row) {
    for (int column = 0; column < 3; ++column) {
      m[row][column] *= scale;
    }
  }
  return *this;
}

CMatrix3f& CMatrix3f::operator+=(const CMatrix3f& other) {
  for (int row = 0; row < 3; ++row) {
    for (int column = 0; column < 3; ++column) {
      m[row][column] += other.m[row][column];
    }
  }
  return *this;
}

void CMatrix3f::AddScaledMatrix(const CMatrix3f& other, float scale) {
  for (int row = 0; row < 3; ++row) {
    for (int column = 0; column < 3; ++column) {
      m[row][column] += other.m[row][column] * scale;
    }
  }
}
