#pragma once

#include "Kyoto/Streams/CInputStream.hpp"
#include "types.h"

class CVector2d;
class CVector3f;

class CVector3d {
public:
  CVector3d() = default;
  constexpr CVector3d(double x, double y, double z) : mX(x), mY(y), mZ(z) {}

  CVector3d(const CVector3f& v);
  inline CVector3d(CInputStream& in)
  : mX(__builtin_bit_cast(double, in.ReadUint64()))
  , mY(__builtin_bit_cast(double, in.ReadUint64()))
  , mZ(__builtin_bit_cast(double, in.ReadUint64())) {}

  static double Dot(const CVector3d& a, const CVector3d& b);
  static CVector3d Cross(const CVector3d& a, const CVector3d& b);

  CVector3d& Normalize();
  bool IsNormalizable() const;
  double Magnitude() const;
  double MagSquared() const;
  CVector3d AsNormalized() const;
  CVector3d AsNormalizedOrZero() const;
  CVector2d DropX() const;
  CVector2d DropY() const;
  CVector2d DropZ() const;
  CVector2d DropRight() const;
  CVector2d DropForward() const;
  CVector2d DropUp() const;
  CVector3d AsRotated90LeftXY() const;
  CVector3d AsRotated90RightXY() const;
  CVector3d AsReflected(const CVector3d& normal) const;
  CVector3d AsFlatVector() const; // without its height
  CVector3d AsFlatDirection() const;
  CVector3f AsCVector3f() const;
  bool IsEqu(const CVector3d& other, double epsilon) const;
  bool IsLessThan(const CVector3d& other, double epsilon) const;
  int GetMajorAxis() const;
  CVector3d& operator+=(const CVector3d& other);
  CVector3d& operator-=(const CVector3d& other);
  CVector3d& operator*=(double s);
  CVector3d& operator/=(double s);

  inline double GetX() const { return mX; }
  inline double GetY() const { return mY; }
  inline double GetZ() const { return mZ; }

  static const CVector3d skZeroVector;
  static const CVector3d skUpVector;
  static const CVector3d skDownVector;
  static const CVector3d skLeftVector;
  static const CVector3d skRightVector;
  static const CVector3d skForwardVector;
  static const CVector3d skBackVector;
  static const CVector3d skOneVector;

private:
  double mX;
  double mY;
  double mZ;
};
CHECK_SIZEOF(CVector3d, 0x18);

CVector3d operator+(const CVector3d& a, const CVector3d& b);
CVector3d operator-(const CVector3d& a, const CVector3d& b);
CVector3d operator-(const CVector3d& a);
CVector3d operator*(const CVector3d& a, double s);
CVector3d operator*(double s, const CVector3d& a);
CVector3d operator/(const CVector3d& a, double s);
bool operator==(const CVector3d& a, const CVector3d& b);
bool operator!=(const CVector3d& a, const CVector3d& b);
