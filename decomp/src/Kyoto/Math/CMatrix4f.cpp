#include "Kyoto/Math/CMatrix4f.hpp"

#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

const CMatrix4f CMatrix4f::skIdentity(1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f,
                                      0.f, 0.f, 0.f, 1.f);

// By cofactors, without a check for a determinant of 0.
CMatrix4f CMatrix4f::Inverted() const {
  const float m00 = m[0][0], m01 = m[0][1], m02 = m[0][2], m03 = m[0][3];
  const float m10 = m[1][0], m11 = m[1][1], m12 = m[1][2], m13 = m[1][3];
  const float m20 = m[2][0], m21 = m[2][1], m22 = m[2][2], m23 = m[2][3];
  const float m30 = m[3][0], m31 = m[3][1], m32 = m[3][2], m33 = m[3][3];

  // Determinants of 2x2 parts, named after their rows and columns.
  const float r23c01 = m31 * m20 - m21 * m30;
  const float r23c02 = m32 * m20 - m22 * m30;
  const float r23c03 = m33 * m20 - m23 * m30;
  const float r23c12 = m21 * m32 - m22 * m31;
  const float r23c13 = m21 * m33 - m31 * m23;
  const float r23c31 = m31 * m23 - m21 * m33;
  const float r23c23 = m22 * m33 - m32 * m23;
  const float r23c32 = m32 * m23 - m22 * m33;
  const float r13c01 = m31 * m10 - m11 * m30;
  const float r13c02 = m32 * m10 - m12 * m30;
  const float r13c03 = m33 * m10 - m13 * m30;
  const float r13c12 = m32 * m11 - m31 * m12;
  const float r13c13 = m11 * m33 - m13 * m31;
  const float r13c23 = m33 * m12 - m13 * m32;
  const float r12c01 = m21 * m10 - m11 * m20;
  const float r12c02 = m22 * m10 - m12 * m20;
  const float r12c03 = m23 * m10 - m13 * m20;
  const float r12c12 = m22 * m11 - m21 * m12;
  const float r12c13 = m11 * m23 - m13 * m21;
  const float r12c23 = m23 * m12 - m13 * m22;

  const float minor00 = (m13 * r23c12 - m11 * r23c32) + m12 * r23c31;
  const float minor01 = m10 * r23c23 - m12 * r23c03 + m13 * r23c02;
  const float minor02 = m10 * r23c13 - m11 * r23c03 + m13 * r23c01;
  const float minor03 = m10 * r23c12 - m11 * r23c02 + m12 * r23c01;
  const float minor10 = m01 * r23c23 - m02 * r23c13 + m03 * r23c12;
  const float minor11 = m00 * r23c23 - m02 * r23c03 + m03 * r23c02;
  const float minor12 = m00 * r23c13 - m01 * r23c03 + m03 * r23c01;
  const float minor13 = m00 * r23c12 - m01 * r23c02 + m02 * r23c01;
  const float minor20 = m01 * r13c23 - m02 * r13c13 + m03 * r13c12;
  const float minor21 = m00 * r13c23 - m02 * r13c03 + m03 * r13c02;
  const float minor22 = m00 * r13c13 - m01 * r13c03 + m03 * r13c01;
  const float minor23 = m00 * r13c12 - m01 * r13c02 + m02 * r13c01;
  const float minor30 = m01 * r12c23 - m02 * r12c13 + m03 * r12c12;
  const float minor31 = m00 * r12c23 - m02 * r12c03 + m03 * r12c02;
  const float minor32 = m00 * r12c13 - m01 * r12c03 + m03 * r12c01;
  const float minor33 = m00 * r12c12 - m01 * r12c02 + m02 * r12c01;

  const float scale = 1.f / (m00 * minor00 - m01 * minor01 + m02 * minor02 - m03 * minor03);
  return CMatrix4f(minor00 * scale, -minor10 * scale, minor20 * scale, -minor30 * scale, //
                   -minor01 * scale, minor11 * scale, -minor21 * scale, minor31 * scale, //
                   minor02 * scale, -minor12 * scale, minor22 * scale, -minor32 * scale, //
                   -minor03 * scale, minor13 * scale, -minor23 * scale, minor33 * scale);
}

CMatrix4f::CMatrix4f(float m00, float m01, float m02, float m03, float m10, float m11, float m12,
                     float m13, float m20, float m21, float m22, float m23, float m30, float m31,
                     float m32, float m33)
: m{{m00, m01, m02, m03}, {m10, m11, m12, m13}, {m20, m21, m22, m23}, {m30, m31, m32, m33}} {}

CMatrix4f::CMatrix4f(CInputStream& in) {
  for (int row = 0; row < 4; ++row) {
    for (int column = 0; column < 4; ++column) {
      m[row][column] = in.ReadReal32();
    }
  }
}

CMatrix4f::CMatrix4f(const CTransform4f& xf) {
  for (int row = 0; row < 3; ++row) {
    for (int column = 0; column < 4; ++column) {
      m[row][column] = xf.Get(row, column);
    }
  }
  m[3][0] = 0.f;
  m[3][1] = 0.f;
  m[3][2] = 0.f;
  m[3][3] = 1.f;
}

void CMatrix4f::PutTo(COutputStream& out) const {
  for (int row = 0; row < 4; ++row) {
    for (int column = 0; column < 4; ++column) {
      out.WriteReal32(m[row][column]);
    }
  }
}

CMatrix4f CMatrix4f::BuildFromColumns(const CVector3f& c0, const CVector3f& c1,
                                      const CVector3f& c2) {
  return CMatrix4f(c0.GetX(), c1.GetX(), c2.GetX(), 0.f, //
                   c0.GetY(), c1.GetY(), c2.GetY(), 0.f, //
                   c0.GetZ(), c1.GetZ(), c2.GetZ(), 0.f, //
                   0.f, 0.f, 0.f, 1.f);
}

CMatrix4f CMatrix4f::BuildFromColumns(const CVector3f& c0, const CVector3f& c1, const CVector3f& c2,
                                      const CVector3f& c3) {
  return CMatrix4f(c0.GetX(), c1.GetX(), c2.GetX(), c3.GetX(), //
                   c0.GetY(), c1.GetY(), c2.GetY(), c3.GetY(), //
                   c0.GetZ(), c1.GetZ(), c2.GetZ(), c3.GetZ(), //
                   0.f, 0.f, 0.f, 1.f);
}

CMatrix4f CMatrix4f::Scale(float scale) { return Scale(scale, scale, scale); }

CMatrix4f CMatrix4f::Scale(float x, float y, float z) {
  return CMatrix4f(x, 0.f, 0.f, 0.f, 0.f, y, 0.f, 0.f, 0.f, 0.f, z, 0.f, 0.f, 0.f, 0.f, 1.f);
}

CMatrix4f CMatrix4f::Scale(const CVector3f& scale) {
  return Scale(scale.GetX(), scale.GetY(), scale.GetZ());
}

CMatrix4f CMatrix4f::Translate(float x, float y, float z) {
  return CMatrix4f(1.f, 0.f, 0.f, x, 0.f, 1.f, 0.f, y, 0.f, 0.f, 1.f, z, 0.f, 0.f, 0.f, 1.f);
}

CMatrix4f CMatrix4f::Translate(const CVector3f& translation) {
  return Translate(translation.GetX(), translation.GetY(), translation.GetZ());
}

CMatrix4f CMatrix4f::GetTranspose() const {
  return CMatrix4f(m[0][0], m[1][0], m[2][0], m[3][0], //
                   m[0][1], m[1][1], m[2][1], m[3][1], //
                   m[0][2], m[1][2], m[2][2], m[3][2], //
                   m[0][3], m[1][3], m[2][3], m[3][3]);
}

CVector3f CMatrix4f::operator*(const CVector3f& v) const {
  return CVector3f(m[0][0] * v.GetX() + m[0][1] * v.GetY() + m[0][2] * v.GetZ() + m[0][3],
                   m[1][0] * v.GetX() + m[1][1] * v.GetY() + m[1][2] * v.GetZ() + m[1][3],
                   m[2][0] * v.GetX() + m[2][1] * v.GetY() + m[2][2] * v.GetZ() + m[2][3]);
}

CVector4f CMatrix4f::operator*(const CVector4f& v) const {
  return CVector4f(
      m[0][0] * v.GetX() + m[0][1] * v.GetY() + m[0][2] * v.GetZ() + m[0][3] * v.GetW(),
      m[1][0] * v.GetX() + m[1][1] * v.GetY() + m[1][2] * v.GetZ() + m[1][3] * v.GetW(),
      m[2][0] * v.GetX() + m[2][1] * v.GetY() + m[2][2] * v.GetZ() + m[2][3] * v.GetW(),
      m[3][0] * v.GetX() + m[3][1] * v.GetY() + m[3][2] * v.GetZ() + m[3][3] * v.GetW());
}

CMatrix4f CMatrix4f::operator*(const CMatrix4f& other) const {
  CMatrix4f result;
  for (int row = 0; row < 4; ++row) {
    for (int column = 0; column < 4; ++column) {
      result.m[row][column] = m[row][0] * other.m[0][column] + m[row][1] * other.m[1][column] +
                              m[row][2] * other.m[2][column] + m[row][3] * other.m[3][column];
    }
  }
  return result;
}

CMatrix4f CMatrix4f::operator*(const CTransform4f& other) const {
  CMatrix4f result;
  for (int row = 0; row < 4; ++row) {
    for (int column = 0; column < 4; ++column) {
      result.m[row][column] = m[row][0] * other.Get(0, column) + m[row][1] * other.Get(1, column) +
                              m[row][2] * other.Get(2, column);
    }
    result.m[row][3] += m[row][3];
  }
  return result;
}

CVector3f CMatrix4f::Rotate(const CVector3f& v) const {
  return CVector3f(m[0][0] * v.GetX() + m[0][1] * v.GetY() + m[0][2] * v.GetZ(),
                   m[1][0] * v.GetX() + m[1][1] * v.GetY() + m[1][2] * v.GetZ(),
                   m[2][0] * v.GetX() + m[2][1] * v.GetY() + m[2][2] * v.GetZ());
}

void CMatrix4f::LeftMultiplyBy(const CMatrix4f& other) {
  const CMatrix4f old = *this;
  for (int row = 0; row < 4; ++row) {
    for (int column = 0; column < 4; ++column) {
      m[row][column] = other.m[row][0] * old.m[0][column] + other.m[row][1] * old.m[1][column] +
                       other.m[row][2] * old.m[2][column] + other.m[row][3] * old.m[3][column];
    }
  }
}

void CMatrix4f::RightMultiplyBy(const CMatrix4f& other) {
  const CMatrix4f old = *this;
  for (int row = 0; row < 4; ++row) {
    for (int column = 0; column < 4; ++column) {
      m[row][column] = old.m[row][0] * other.m[0][column] + old.m[row][1] * other.m[1][column] +
                       old.m[row][2] * other.m[2][column] + old.m[row][3] * other.m[3][column];
    }
  }
}

void CMatrix4f::operator*=(const CMatrix4f& other) { RightMultiplyBy(other); }

void CMatrix4f::operator*=(float scale) {
  for (int row = 0; row < 4; ++row) {
    for (int column = 0; column < 4; ++column) {
      m[row][column] *= scale;
    }
  }
}

CVector3f CMatrix4f::MultiplyOneOverW(const CVector3f& v) const {
  return *this * v * (1.f / MultiplyGetW(v));
}

float CMatrix4f::MultiplyGetW(const CVector3f& v) const {
  return m[3][0] * v.GetX() + m[3][1] * v.GetY() + m[3][2] * v.GetZ() + m[3][3];
}
