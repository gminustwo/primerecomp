#pragma once

#include "types.h"

#include "Kyoto/Math/CMath.hpp"

class CInputStream;
class COutputStream;
class CRelAngle;

class CVector3f {
public:
  enum ESpecialInit { kSI_Uninitialized }; // the value's name is a guess

  CVector3f() = default;
  explicit CVector3f(ESpecialInit) {}
  constexpr CVector3f(float x, float y, float z) : mX(x), mY(y), mZ(z) {}
  CVector3f(CInputStream& in);
  void PutTo(COutputStream& out) const;

  static CVector3f Slerp(const CVector3f& a, const CVector3f& b, const CRelAngle& angle);
  static float GetAngleDiff(const CVector3f& a, const CVector3f& b);
  static bool IsAngleBetweenLessThan(const CVector3f& a, const CVector3f& b, const CRelAngle& angle);
  static bool IsAngleBetweenLessThanUsingCos(const CVector3f& a, const CVector3f& b, float cosAngle);
  // Rounds to steps of 2^-20; three components that differ only by rounding become equal.
  static CVector3f FixPrecisionScaleError(const CVector3f& scale);

  void Normalize();
  float NormalizeWithMagnitude();
  void NormalizeOrZero();
  float NormalizeOrZeroWithMagnitude();
  bool IsNormalizable() const;
  float Magnitude() const;
  CVector3f AsNormalized() const;
  CVector3f AsNormalizedOrZero() const;
  bool IsEqualTo(const CVector3f& other, float epsilon) const;
  bool IsLessThan(const CVector3f& other, float epsilon) const;
  int GetLargestMagnitudeDim() const;
  int GetSmallestMagnitudeDim() const;

  inline float GetX() const { return mX; }
  inline float GetY() const { return mY; }
  inline float GetZ() const { return mZ; }
  inline void SetX(float v) { mX = v; }
  inline void SetY(float v) { mY = v; }
  inline void SetZ(float v) { mZ = v; }
  const float* GetPtr() const { return &mX; }
  inline float operator[](int i) const { return (&mX)[i]; }
  inline float& operator[](int i) { return (&mX)[i]; }

  static inline float Dot(const CVector3f& a, const CVector3f& b) {
    return a.mX * b.mX + a.mY * b.mY + a.mZ * b.mZ;
  }
  static inline CVector3f Cross(const CVector3f& a, const CVector3f& b) {
    return CVector3f(a.mY * b.mZ - a.mZ * b.mY, a.mZ * b.mX - a.mX * b.mZ,
                     a.mX * b.mY - a.mY * b.mX);
  }
  inline bool IsNonZero() const { return mX != 0.f || mY != 0.f || mZ != 0.f; }
  inline float MagSquared() const { return mX * mX + mY * mY + mZ * mZ; }

  friend inline CVector3f operator+(const CVector3f& a, const CVector3f& b) {
    return CVector3f(a.mX + b.mX, a.mY + b.mY, a.mZ + b.mZ);
  }
  friend inline CVector3f operator-(const CVector3f& a, const CVector3f& b) {
    return CVector3f(a.mX - b.mX, a.mY - b.mY, a.mZ - b.mZ);
  }
  friend inline CVector3f operator*(const CVector3f& a, float s) {
    return CVector3f(a.mX * s, a.mY * s, a.mZ * s);
  }
  friend inline CVector3f operator*(float s, const CVector3f& a) { return a * s; }
  friend inline CVector3f operator/(const CVector3f& a, float s) { return a * (1.f / s); }
  inline CVector3f operator-() const { return CVector3f(-mX, -mY, -mZ); }
  inline CVector3f& operator+=(const CVector3f& other) {
    mX += other.mX;
    mY += other.mY;
    mZ += other.mZ;
    return *this;
  }
  inline CVector3f& operator-=(const CVector3f& other) {
    mX -= other.mX;
    mY -= other.mY;
    mZ -= other.mZ;
    return *this;
  }
  inline CVector3f& operator*=(float s) {
    mX *= s;
    mY *= s;
    mZ *= s;
    return *this;
  }
  inline bool operator==(const CVector3f& other) const {
    return mX == other.mX && mY == other.mY && mZ == other.mZ;
  }
  static inline CVector3f Lerp(const CVector3f& from, const CVector3f& to, float t) { return (1.f - t) * from + t * to; }
  static inline CVector3f ByElementMultiply(const CVector3f& a, const CVector3f& b) {
    return CVector3f(a.mX * b.mX, a.mY * b.mY, a.mZ * b.mZ);
  }
  static inline CVector3f ByElementMin(const CVector3f& a, const CVector3f& b) {
    return CVector3f(CMath::FastMin(a.mX, b.mX), CMath::FastMin(a.mY, b.mY),
                     CMath::FastMin(a.mZ, b.mZ));
  }
  static inline CVector3f ByElementMax(const CVector3f& a, const CVector3f& b) {
    return CVector3f(CMath::FastMax(a.mX, b.mX), CMath::FastMax(a.mY, b.mY),
                     CMath::FastMax(a.mZ, b.mZ));
  }

  static const CVector3f skOneVector;
  static const CVector3f skZeroVector;
  static const CVector3f skBackVector;
  static const CVector3f skForwardVector;
  static const CVector3f skLeftVector;
  static const CVector3f skRightVector;
  static const CVector3f skUpVector;
  static const CVector3f skDownVector;
  static const float skMinNormalizableMagnitude;
  static const float skMaxMagnitudeErrorAfterNormalize;

private:
  float mX;
  float mY;
  float mZ;
};
CHECK_SIZEOF(CVector3f, 0xc);
