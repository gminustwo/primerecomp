#pragma once

#include "types.h"

#include "Kyoto/Math/CVector3f.hpp"

class CMatrix3f;
class CMatrix4f;
class CRelAngle;
class CScale3f;
class CUnitVector3f;

// Three rows of four, the translation in the last column, as on the GameCube.
// Y is up and Z is forward in Remastered; the columns are left (+X), up and forward.
class CTransform4f {
public:
  CTransform4f() = default;
  constexpr CTransform4f(float m00, float m01, float m02, float m03, float m10, float m11, float m12,
                         float m13, float m20, float m21, float m22, float m23)
  : m{{m00, m01, m02, m03}, {m10, m11, m12, m13}, {m20, m21, m22, m23}} {}
  CTransform4f(CInputStream& in);
  CTransform4f(const CMatrix3f& rotation, const CVector3f& translation);
  void PutTo(COutputStream& out) const;

  static CTransform4f LookAt(const CVector3f& eye, const CVector3f& target, const CVector3f& up,
                             float epsilon);
  static CTransform4f MakeRotationsBasedOnDir(const CUnitVector3f& dir);
  static CTransform4f Shearing(float xy, float xz, float yx, float yz, float zx, float zy);
  static CTransform4f RotateX(const CRelAngle& angle);
  static CTransform4f RotateY(const CRelAngle& angle);
  static CTransform4f RotateZ(const CRelAngle& angle);
  static CTransform4f RotateAxisAngle(const CUnitVector3f& axis, const CRelAngle& angle);
  static CTransform4f RotateZYXTranslate(const CRelAngle& z, const CRelAngle& y, const CRelAngle& x,
                                         const CVector3f& translation);
  static CTransform4f Scale(float scale);
  static CTransform4f Scale(float x, float y, float z);
  static CTransform4f Scale(const CVector3f& scale);
  static CTransform4f Scale(const CScale3f& scale);
  static CTransform4f Translate(float x, float y, float z);
  static CTransform4f Translate(const CVector3f& translation);
  static CTransform4f FromColumns(const CVector3f& c0, const CVector3f& c1, const CVector3f& c2,
                                  const CVector3f& c3);
  static CTransform4f FromRows(const CVector3f& r0, const CVector3f& r1, const CVector3f& r2,
                               const CVector3f& translation);
  static CTransform4f From4x4(const CMatrix4f& matrix);
  static CTransform4f TextureTransform(float offsetU, float offsetV, float scaleU, float scaleV,
                                       float angle);
  static void TextureTransform2x4(float* out, float offsetU, float offsetV, float scaleU,
                                  float scaleV, float angle);
  static void TransformCVector3fArray(const CTransform4f* xf, const CVector3f* in,
                                      const CVector3f* out, int count);
  static void GetInverse(CTransform4f* out, const CTransform4f& in);

  bool CanMakeUpright() const;
  void MakeUpright();
  void RotateLocalX(const CRelAngle& angle);
  void RotateLocalY(const CRelAngle& angle);
  void RotateLocalZ(const CRelAngle& angle);
  void LeftScaleSelfBy(const CVector3f& scale);
  void ScaleBy(float scale);
  void Orthonormalize();
  CTransform4f AsTranslated(const CVector3f& offset) const;
  CTransform4f AsOrthonormalized() const;
  CMatrix3f BuildMatrix3f() const;
  CTransform4f MultiplyIgnoreTranslation(const CTransform4f& other) const;
  CTransform4f MultiplyRotation(const CTransform4f& other) const;
  CVector3f ExtractAxisScale() const;
  CVector3f ExtractAndRemoveAxisScale();
  CTransform4f GetInverse() const;
  CTransform4f GetInverse_Fallback() const;
  CTransform4f GetQuickInverse() const;
  CTransform4f GetTranspose() const;
  CTransform4f GetInverseTranspose() const;
  CTransform4f GetInverseTranspose_Fallback() const;
  float GetDeterminant() const;
  CTransform4f GetRotation() const;
  CTransform4f WithTranslation(const CVector3f& translation) const;
  void SetRotation(const CMatrix3f& rotation);
  void SetRotation(const CTransform4f& rotation);
  bool IsInvertible() const;
  bool HasScale() const;
  bool IsValid() const;
  CVector3f GetTranslation() const;
  CVector3f Rotate(const CVector3f& v) const;
  CVector3f TransposeRotate(const CVector3f& v) const;
  CVector3f TransposeMultiply(const CVector3f& v) const;
  CVector3f operator*(const CVector3f& v) const;
  CTransform4f operator*(const CTransform4f& other) const;

  float Get(int row, int column) const { return m[row][column]; }
  inline void Set(int row, int column, float value) { m[row][column] = value; } // the name is a guess
  const float* GetRowPtr(int row) const { return m[row]; }
  inline CVector3f GetRow(int row) const { return CVector3f(m[row][0], m[row][1], m[row][2]); }
  CVector3f GetColumn(int column) const {
    return CVector3f(m[0][column], m[1][column], m[2][column]);
  }

  inline void SetTranslation(const CVector3f& v) { SetColumn(3, v); }
  inline void SetRight(const CVector3f& v) { SetColumn(0, v); }
  inline void SetUp(const CVector3f& v) { SetColumn(1, v); }
  inline void SetForward(const CVector3f& v) { SetColumn(2, v); }
  inline void AddTranslation(const CVector3f& v) {
    m[0][3] += v.GetX();
    m[1][3] += v.GetY();
    m[2][3] += v.GetZ();
  }

  static const CTransform4f skIdentity;

private:
  void SetColumn(int column, const CVector3f& v) {
    m[0][column] = v.GetX();
    m[1][column] = v.GetY();
    m[2][column] = v.GetZ();
  }

  float m[3][4];
};
CHECK_SIZEOF(CTransform4f, 0x30);

bool operator==(const CTransform4f& a, const CTransform4f& b);

namespace NTransform4f {
void Mul(CTransform4f& out, const CTransform4f& a, const CTransform4f& b);
}
