#pragma once

#include "Kyoto/Math/CVector3f.hpp"

class CMatrix3d;
class CMatrix3f;
class CQuaternion;
class CTransform4f;

// An axis whose length is the angle in radians.
class CAxisAngle : public CVector3f {
public:
  CAxisAngle() = default;
  explicit constexpr CAxisAngle(const CVector3f& v) : CVector3f(v) {}
  void PutTo(COutputStream& out) const;

  static CAxisAngle FromMatrix3f(const CMatrix3f& matrix);
  static CAxisAngle FromQuaternion(const CQuaternion& quat);
  static CAxisAngle FromMatrix3d(const CMatrix3d& matrix);
  static CAxisAngle FromTransform4f(const CTransform4f& xf);
  static CMatrix3f ToMatrix3f(const CAxisAngle& axisAngle);
  static CQuaternion ToQuaternion(const CAxisAngle& axisAngle);
  static CMatrix3d ToMatrix3d(const CAxisAngle& axisAngle);
  static CTransform4f ToTransform4f(const CAxisAngle& axisAngle);

  void PrecisionFix(); // clears what is almost zero

  // Remastered's code uses CVector3f::skZeroVector for it.
  static inline const CAxisAngle& ZeroRotation() {
    return static_cast< const CAxisAngle& >(skZeroVector);
  }

  static const float skEpsilon; // the usual one for close_enough
};
CHECK_SIZEOF(CAxisAngle, 0xc);

bool close_enough(const CAxisAngle& a, const CAxisAngle& b, float epsilon);
bool small_enough(const CAxisAngle& v, float epsilon);
