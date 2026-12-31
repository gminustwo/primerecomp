#pragma once

#include "types.h"

class CVector2d {
public:
  CVector2d() = default;
  constexpr CVector2d(double x, double y) : mX(x), mY(y) {}

  CVector2d& Normalize();
  CVector2d& NormalizeOrZero();
  double NormalizeWithMagnitude();
  double NormalizeOrZeroWithMagnitude();
  bool IsNormalizable() const;
  double Magnitude() const;
  inline double MagSquared() const { return mX * mX + mY * mY; }
  CVector2d AsNormalized() const;
  CVector2d AsNormalizedOrZero() const;
  int GetLargestMagnitudeDim() const;
  int GetSmallestMagnitudeDim() const;
  CVector2d& operator*=(double s);
  CVector2d& operator/=(double s);

  inline double GetX() const { return mX; }
  inline double GetY() const { return mY; }

  static const CVector2d skZeroVector;

private:
  double mX;
  double mY;
};
CHECK_SIZEOF(CVector2d, 0x10);

bool operator==(const CVector2d& a, const CVector2d& b);
CVector2d operator*(const CVector2d& a, const double& s);
CVector2d operator*(const double& s, const CVector2d& a);
CVector2d operator/(const CVector2d& a, const double& s);
