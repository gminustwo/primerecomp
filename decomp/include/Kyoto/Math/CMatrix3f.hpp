#pragma once

#include "types.h"

#include "Kyoto/Math/CVector3f.hpp"

class CRelAngle;
class CTransform4f;

// Row-major, as on the GameCube.
class CMatrix3f {
public:
  CMatrix3f() = default;
  constexpr CMatrix3f(float m00, float m01, float m02, float m10, float m11, float m12, float m20,
                      float m21, float m22)
  : m{{m00, m01, m02}, {m10, m11, m12}, {m20, m21, m22}} {}
  CMatrix3f(const CVector3f& row0, const CVector3f& row1, const CVector3f& row2);
  CMatrix3f(const CMatrix3f& matrix, float scale);
  CMatrix3f(const CMatrix3f& a, float scaleA, const CMatrix3f& b, float scaleB);
  CMatrix3f(CInputStream& in);
  void PutTo(COutputStream& out) const;

  static CMatrix3f FromColumns(const CVector3f& c0, const CVector3f& c1, const CVector3f& c2);
  static CMatrix3f RotateX(const CRelAngle& angle);
  static CMatrix3f RotateY(const CRelAngle& angle);
  static CMatrix3f RotateZ(const CRelAngle& angle);
  static CMatrix3f MultiplyMatrix(const CMatrix3f& a, const CMatrix3f& b);
  static CMatrix3f MultiplyMatrix(const CMatrix3f& a, const CTransform4f& b);
  static CMatrix3f BuildOrthogonal(const CTransform4f& xf);
  static void ExtractScale(const CMatrix3f& matrix, CMatrix3f* rotation, CVector3f* scale);

  CMatrix3f Orthonormalized() const;
  CVector3f TransposeMultiply(const CVector3f& v) const;
  float Determinant() const;
  void FixOrthogonalIfNecessary();
  void AddScaledMatrix(const CMatrix3f& other, float scale);
  CVector3f operator*(const CVector3f& v) const;
  CMatrix3f operator*(const CMatrix3f& other) const;
  CMatrix3f& operator*=(float scale);
  CMatrix3f& operator+=(const CMatrix3f& other);

  float Get(int row, int column) const { return m[row][column]; }
  CVector3f GetColumn(int column) const {
    return CVector3f(m[0][column], m[1][column], m[2][column]);
  }

  static const CMatrix3f skIdentity;

private:
  float m[3][3];
};
CHECK_SIZEOF(CMatrix3f, 0x24);
