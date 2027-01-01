#pragma once

#include "types.h"

#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3d.hpp"

// CTransform4f in doubles.
class CTransform4d {
public:
  CTransform4d() = default;
  constexpr CTransform4d(double m00, double m01, double m02, double m03, double m10, double m11,
                         double m12, double m13, double m20, double m21, double m22, double m23)
  : m{{m00, m01, m02, m03}, {m10, m11, m12, m13}, {m20, m21, m22, m23}} {}
  CTransform4d(CInputStream& in);
  void PutTo(COutputStream& out) const;

  static CTransform4d Convert(const CTransform4f& xf);
  static CTransform4d FromColumns(const CVector3d& c0, const CVector3d& c1, const CVector3d& c2,
                                  const CVector3d& c3);
  static CTransform4d RotateX(const CRelAngle& angle);
  static CTransform4d RotateY(const CRelAngle& angle);
  static CTransform4d RotateZ(const CRelAngle& angle);

  CTransform4f AsTransform4f() const;
  bool IsValid() const;
  double GetDeterminant() const;
  bool IsInvertable() const;
  CTransform4d GetInverse() const;
  CTransform4d GetInverse_Fallback() const;
  CTransform4d Orthonormalized() const;
  CVector3d ExtractAxisScale() const;
  CVector3d TransposeRotate(const CVector3d& v) const;
  CTransform4d operator*(const CTransform4d& other) const;

  double Get(int row, int column) const { return m[row][column]; }

  static const CTransform4d skIdentity;

private:
  double m[3][4];
};
CHECK_SIZEOF(CTransform4d, 0x60);

bool operator==(const CTransform4d& a, const CTransform4d& b);
