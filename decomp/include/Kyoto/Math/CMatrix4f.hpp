#pragma once

#include "types.h"

#include "Kyoto/Math/CVector3f.hpp"

class CTransform4f;
class CVector4f;

// Row-major, as on the GameCube.
class CMatrix4f {
public:
  CMatrix4f() = default;
  CMatrix4f(float m00, float m01, float m02, float m03, float m10, float m11, float m12, float m13,
            float m20, float m21, float m22, float m23, float m30, float m31, float m32, float m33);
  CMatrix4f(CInputStream& in);
  CMatrix4f(const CTransform4f& xf);
  void PutTo(COutputStream& out) const;

  static CMatrix4f BuildFromColumns(const CVector3f& c0, const CVector3f& c1, const CVector3f& c2);
  static CMatrix4f BuildFromColumns(const CVector3f& c0, const CVector3f& c1, const CVector3f& c2,
                                    const CVector3f& c3);
  static CMatrix4f Scale(float scale);
  static CMatrix4f Scale(float x, float y, float z);
  static CMatrix4f Scale(const CVector3f& scale);
  static CMatrix4f Translate(float x, float y, float z);
  static CMatrix4f Translate(const CVector3f& translation);

  CMatrix4f Inverted() const;
  CMatrix4f GetTranspose() const;
  CVector3f Rotate(const CVector3f& v) const;
  void LeftMultiplyBy(const CMatrix4f& other);
  void RightMultiplyBy(const CMatrix4f& other);
  CVector3f MultiplyOneOverW(const CVector3f& v) const;
  float MultiplyGetW(const CVector3f& v) const;
  CVector3f operator*(const CVector3f& v) const;
  CVector4f operator*(const CVector4f& v) const;
  CMatrix4f operator*(const CMatrix4f& other) const;
  CMatrix4f operator*(const CTransform4f& other) const;
  void operator*=(const CMatrix4f& other);
  void operator*=(float scale);

  float Get(int row, int column) const { return m[row][column]; }

  static const CMatrix4f skIdentity;

private:
  float m[4][4];
};
CHECK_SIZEOF(CMatrix4f, 0x40);
