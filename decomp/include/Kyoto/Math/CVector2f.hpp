#pragma once

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "types.h"

class CRelAngle;

class CVector2f {
public:
  CVector2f() = default;
  constexpr CVector2f(float x, float y) : mX(x), mY(y) {}

  inline CVector2f(CInputStream& in) : mX(in.ReadReal32()), mY(in.ReadReal32()) {}
  inline void PutTo(COutputStream& out) const {
    out.WriteReal32(mX);
    out.WriteReal32(mY);
  }

  static float GetAngleDiff(const CVector2f& a, const CVector2f& b);
  static bool IsAngleBetweenLessThan(const CVector2f& a, const CVector2f& b, const CRelAngle& angle);
  static bool IsAngleBetweenLessThanUsingCos(const CVector2f& a, const CVector2f& b, float cosAngle);
  static inline float Dot(const CVector2f& a, const CVector2f& b) {
    return a.mX * b.mX + a.mY * b.mY;
  }

  CVector2f& Normalize();
  CVector2f& NormalizeOrZero();
  float NormalizeWithMagnitude();
  float NormalizeOrZeroWithMagnitude();
  bool IsNormalizable() const;
  float Magnitude() const;
  inline float MagSquared() const { return mX * mX + mY * mY; }
  CVector2f AsNormalized() const;
  CVector2f AsNormalizedOrZero() const;
  int GetLargestMagnitudeDim() const;
  int GetSmallestMagnitudeDim() const;
  CVector2f& operator*=(float s);
  CVector2f& operator/=(float s);

  inline float GetX() const { return mX; }
  inline float GetY() const { return mY; }
  inline void SetX(float v) { mX = v; }
  inline void SetY(float v) { mY = v; }
  inline float& operator[](int i) { return (&mX)[i]; }

  static const CVector2f skZeroVector;
  static const CVector2f skOneVector;
  static const float skMinNormalizableMagnitude;
  static const float skMaxMagnitudeErrorAfterNormalize;

private:
  float mX;
  float mY;
};
CHECK_SIZEOF(CVector2f, 0x8);

extern const CVector2f svector2_Identity; // it has zeros

bool operator==(const CVector2f& a, const CVector2f& b);
CVector2f operator*(const CVector2f& a, const float& s);
CVector2f operator*(const float& s, const CVector2f& a);
CVector2f operator/(const CVector2f& a, const float& s);
