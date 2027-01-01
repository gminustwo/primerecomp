#pragma once

#include "types.h"

#include "Kyoto/Math/CVector3f.hpp"

class CMatrix3f;
class CNUQuaternion;
class CRelAngle;
class CTransform4f;
class CUnitVector3f;

class CQuaternion {
public:
  CQuaternion() = default;
  constexpr CQuaternion(float w, float x, float y, float z) : mW(w), mImaginary(x, y, z) {}
  constexpr CQuaternion(float w, const CVector3f& imaginary) : mW(w), mImaginary(imaginary) {}
  CQuaternion(CInputStream& in);
  void PutTo(COutputStream& out) const;

  static CQuaternion FromMatrix(const CMatrix3f& matrix);
  static CQuaternion FromMatrix(const CTransform4f& matrix);
  static CQuaternion FromNUQuaternion(const CNUQuaternion& quat);
  // Splits off the scale; the rest is made orthogonal first.
  static CQuaternion BuildFromNonOrthogonal(const CMatrix3f& matrix, CVector3f* scale);
  static CQuaternion AxisAngle(const CUnitVector3f& axis, const CRelAngle& angle);
  static CQuaternion PitchRotation(const CRelAngle& angle);
  static CQuaternion YawRotation(const CRelAngle& angle);
  static CQuaternion RollRotation(const CRelAngle& angle);
  static CQuaternion LookAt(const CUnitVector3f& source, const CUnitVector3f& dest,
                            const CRelAngle& maxAngle);
  static CQuaternion ShortestRotationArc(const CVector3f& from, const CVector3f& to);
  static CQuaternion ShortestRotationArcClamped(const CVector3f& from, const CVector3f& to,
                                                const CRelAngle& maxAngle);
  // Safe: also for (almost) equal and opposite directions. Both must have length 1.
  static CQuaternion SafeShortestRotationArc(const CVector3f& from, const CVector3f& to);
  static CQuaternion SafeShortestRotationArcClamped(const CVector3f& from, const CVector3f& to,
                                                    const CRelAngle& maxAngle);
  static CQuaternion Lerp(const CQuaternion& a, const CQuaternion& b, float t);
  static CQuaternion LerpLocal(const CQuaternion& a, const CQuaternion& b, float t);
  static CQuaternion Slerp(const CQuaternion& a, const CQuaternion& b, float t);
  static CQuaternion SlerpLocal(const CQuaternion& a, const CQuaternion& b, float t);
  static CQuaternion Multiply(const CQuaternion& a, const CQuaternion& b);
  static CQuaternion MultiplyLocal(const CQuaternion& a, const CQuaternion& b);

  CMatrix3f BuildTransform() const;
  CTransform4f BuildTransform4f() const;
  CTransform4f BuildTransform4f(const CVector3f& translation) const;
  CTransform4f BuildTransform4f(const CVector3f& translation, const CVector3f& scale) const;
  CQuaternion BuildNormalized() const;
  CVector3f GetForwardVector() const;
  CVector3f GetUpVector() const;
  CVector3f GetLeftVector() const;
  CVector3f Transform(const CVector3f& v) const;
  CVector3f TransformInv(const CVector3f& v) const;
  CRelAngle AngleFrom(const CQuaternion& other) const;
  bool IsValidQuaternion(float epsilon) const;

  float GetScalar() const { return mW; }
  const CVector3f& GetVector() const { return mImaginary; }
  float AxisX() const { return mImaginary.GetX(); }
  float AxisY() const { return mImaginary.GetY(); }
  float AxisZ() const { return mImaginary.GetZ(); }

  // The same as Transform and TransformInv without a call. The names are guesses.
  inline CVector3f TransformLocal(const CVector3f& v) const {
    const float x = mImaginary.GetX();
    const float y = mImaginary.GetY();
    const float z = mImaginary.GetZ();
    const float scalar = v.GetX() * x + v.GetY() * y + v.GetZ() * z;
    const float outX = v.GetZ() * y + v.GetX() * mW - v.GetY() * z;
    const float outY = v.GetX() * z + v.GetY() * mW - v.GetZ() * x;
    const float outZ = v.GetY() * x + v.GetZ() * mW - v.GetX() * y;
    return CVector3f(x * scalar + mW * outX - z * outY + y * outZ,
                     y * scalar + mW * outY - x * outZ + z * outX,
                     z * scalar + mW * outZ - y * outX + x * outY);
  }
  inline CVector3f TransformInvLocal(const CVector3f& v) const {
    const float x = mImaginary.GetX();
    const float y = mImaginary.GetY();
    const float z = mImaginary.GetZ();
    const float scalar = v.GetX() * x + v.GetY() * y + v.GetZ() * z;
    const float outX = v.GetX() * mW - v.GetZ() * y + v.GetY() * z;
    const float outY = v.GetY() * mW - v.GetX() * z + v.GetZ() * x;
    const float outZ = v.GetZ() * mW - v.GetY() * x + v.GetX() * y;
    return CVector3f(x * scalar + mW * outX + z * outY - y * outZ,
                     y * scalar + mW * outY + x * outZ - z * outX,
                     z * scalar + mW * outZ + y * outX - x * outY);
  }

  static inline float Dot(const CQuaternion& a, const CQuaternion& b) {
    return a.mW * b.mW + a.AxisX() * b.AxisX() + a.AxisY() * b.AxisY() + a.AxisZ() * b.AxisZ();
  }

  static const CQuaternion sNoRotation;

private:
  float mW;
  CVector3f mImaginary;
};
CHECK_SIZEOF(CQuaternion, 0x10);

bool operator==(const CQuaternion& a, const CQuaternion& b);
