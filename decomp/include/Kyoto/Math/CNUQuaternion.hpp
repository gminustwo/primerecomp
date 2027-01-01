#pragma once

#include "types.h"

#include "Kyoto/Math/CVector3f.hpp"

class CAxisAngle;
class CMatrix3f;
class CQuaternion;

// A quaternion that need not have length 1.
class CNUQuaternion {
public:
  CNUQuaternion(float w, const CVector3f& imaginary);
  CNUQuaternion(float w, float x, float y, float z);

  static CNUQuaternion BuildFromAxisAngle(const CVector3f& axis, float angle);
  static CNUQuaternion BuildFromAxisAngle(const CAxisAngle& axisAngle);
  static CNUQuaternion BuildFromQuaternion(const CQuaternion& quat);
  static CNUQuaternion BuildFromMatrix3f(const CMatrix3f& matrix);

  CNUQuaternion operator*(const CNUQuaternion& rhs) const;
  CNUQuaternion& operator+=(const CNUQuaternion& rhs);
  CNUQuaternion AsNormalized() const;
  CMatrix3f BuildTransform() const;

  float GetScalar() const { return mW; }
  const CVector3f& GetVector() const { return mImaginary; }

private:
  float mW;
  CVector3f mImaginary;
};
CHECK_SIZEOF(CNUQuaternion, 0x10);

CNUQuaternion operator*(const CNUQuaternion& a, float s);
CNUQuaternion operator*(float s, const CNUQuaternion& a);
CNUQuaternion operator/(const CNUQuaternion& a, float s);
CNUQuaternion operator*(const CVector3f& a, const CNUQuaternion& b); // a's scalar is 0
CNUQuaternion operator+(const CNUQuaternion& a, const CNUQuaternion& b);
CNUQuaternion operator-(const CNUQuaternion& a, const CNUQuaternion& b);
