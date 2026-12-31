#pragma once

#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

// Where an object is going to be: what the integrators predict.
class CPhysicsMotionState {
public:
  inline CPhysicsMotionState(const CVector3f& translation, const CQuaternion& rotation,
                             const CVector3f& velocity, const CAxisAngle& angularVelocity)
  : mTranslation(translation)
  , mRotation(rotation)
  , mVelocity(velocity)
  , mAngularVelocity(angularVelocity) {}

  static CPhysicsMotionState NoMovement();
  CTransform4f GetTargetTransform() const;

  inline const CVector3f& GetTranslation() const { return mTranslation; }
  inline const CQuaternion& GetRotation() const { return mRotation; }
  inline const CVector3f& GetVelocity() const { return mVelocity; }
  inline const CAxisAngle& GetAngularVelocity() const { return mAngularVelocity; }
  inline void SetTranslation(const CVector3f& translation) { mTranslation = translation; }
  inline void SetVelocity(const CVector3f& velocity) { mVelocity = velocity; }
  inline void SetRotation(const CQuaternion& rotation) { mRotation = rotation; }
  inline void SetAngularVelocity(const CAxisAngle& velocity) { mAngularVelocity = velocity; }

private:
  CVector3f mTranslation;
  CQuaternion mRotation;
  CVector3f mVelocity;
  CAxisAngle mAngularVelocity;
};
CHECK_SIZEOF(CPhysicsMotionState, 0x34);

namespace NPhysicsUtils {
// Inlined wherever physics needs a matrix; the name is a guess. CQuaternion::BuildTransform4f does
// the same out of line.
static inline CTransform4f build_transform(const CQuaternion& q, const CVector3f& t) {
  const float x2 = q.AxisX() + q.AxisX();
  const float y2 = q.AxisY() + q.AxisY();
  const float z2 = q.AxisZ() + q.AxisZ();
  const float wx = q.GetScalar() * x2;
  const float wy = q.GetScalar() * y2;
  const float wz = q.GetScalar() * z2;
  const float xx = q.AxisX() * x2;
  const float xy = x2 * q.AxisY();
  const float xz = x2 * q.AxisZ();
  const float yy = q.AxisY() * y2;
  const float yz = y2 * q.AxisZ();
  const float zz = q.AxisZ() * z2;
  return CTransform4f(1.f - yy - zz, xy - wz, xz + wy, t.GetX(), //
                      xy + wz, 1.f - xx - zz, yz - wx, t.GetY(), //
                      xz - wy, wx + yz, 1.f - xx - yy, t.GetZ());
}
} // namespace NPhysicsUtils
