#pragma once

#include "Kyoto/Math/CVector3d.hpp"
#include "types.h"

class CMatrix3f;
class CQuaternionD;

// CMatrix3f in doubles.
class CMatrix3d {
public:
  CMatrix3d() = default;
  constexpr CMatrix3d(double m00, double m01, double m02, double m10, double m11, double m12,
                      double m20, double m21, double m22)
  : m{{m00, m01, m02}, {m10, m11, m12}, {m20, m21, m22}} {}

  static CMatrix3d FromColumns(const CVector3d& c0, const CVector3d& c1, const CVector3d& c2);
  static CMatrix3d RotateX(double angle);
  static CMatrix3d RotateY(double angle);
  static CMatrix3d RotateZ(double angle);
  static void MultiplyMatrix(CMatrix3d* out, const CMatrix3d& a, const CMatrix3d& b);
  static void ExtractScale(const CMatrix3d& matrix, CMatrix3d* rotation, CVector3d* scale);
  static void ExtractScale(const CMatrix3d& matrix, CQuaternionD* rotation, CVector3d* scale);

  CMatrix3d Orthonormalized() const;
  CMatrix3d Inverted() const;
  CMatrix3f AsMatrix3f() const;
  CVector3d operator*(const CVector3d& v) const;
  CMatrix3d operator*(const CMatrix3d& other) const;

  double Get(int row, int column) const { return m[row][column]; }
  CVector3d GetColumn(int column) const {
    return CVector3d(m[0][column], m[1][column], m[2][column]);
  }

  static const CMatrix3d sIdentity;

private:
  double m[3][3];
};
CHECK_SIZEOF(CMatrix3d, 0x48);
