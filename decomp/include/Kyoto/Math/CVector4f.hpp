#pragma once

#include "types.h"

class CInputStream;
class COutputStream;

class CVector4f {
public:
  CVector4f() = default;
  constexpr CVector4f(float x, float y, float z, float w) : mX(x), mY(y), mZ(z), mW(w) {}
  CVector4f(CInputStream& in);
  void PutTo(COutputStream& out) const;

  CVector4f& Normalize();
  float Magnitude() const;
  inline float MagSquared() const { return mX * mX + mY * mY + mZ * mZ + mW * mW; }
  float GetMinComponent() const;
  float GetMaxComponent() const;
  CVector4f AsNormalized() const;
  bool IsValid() const;
  bool IsNormalizable() const;
  bool CanBeNormalized() const;
  bool IsEqu(const CVector4f& other, float epsilon) const;
  bool IsLessThan(const CVector4f& other, float epsilon) const;

  inline float GetX() const { return mX; }
  inline float GetY() const { return mY; }
  inline float GetZ() const { return mZ; }
  inline float GetW() const { return mW; }
  inline void SetX(float v) { mX = v; }
  inline void SetZ(float v) { mZ = v; }
  inline void SetW(float v) { mW = v; }

  static const CVector4f skZeroVector;
  static const CVector4f skOneVector;
  static const float skMinNormalizableMagnitude;
  static const float skMaxMagnitudeErrorAfterNormalize;

private:
  float mX;
  float mY;
  float mZ;
  float mW;
};
CHECK_SIZEOF(CVector4f, 0x10);
