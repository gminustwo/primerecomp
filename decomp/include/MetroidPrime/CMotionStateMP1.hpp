#pragma once

#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CNUQuaternion.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

// Where a CPhysicsActorMP1 is and moves to, or how much that changes.
class CMotionStateMP1 {
public:
  inline CMotionStateMP1(const CVector3f& translation, const CNUQuaternion& orientation,
                         const CVector3f& velocity, const CAxisAngle& angularMomentum)
  : mTranslation(translation)
  , mOrientation(orientation)
  , mVelocity(velocity)
  , mAngularMomentum(angularMomentum) {}

  inline const CVector3f& GetTranslation() const { return mTranslation; }
  inline void SetTranslation(const CVector3f& translation) { mTranslation = translation; }
  inline const CNUQuaternion& GetOrientation() const { return mOrientation; }
  inline const CVector3f& GetVelocity() const { return mVelocity; }
  inline void SetVelocity(const CVector3f& velocity) { mVelocity = velocity; }
  inline const CAxisAngle& GetAngularMomentum() const { return mAngularMomentum; }

private:
  CVector3f mTranslation;
  CNUQuaternion mOrientation;
  CVector3f mVelocity; // times the mass, whatever the GameCube game called it
  CAxisAngle mAngularMomentum;
};
CHECK_SIZEOF(CMotionStateMP1, 0x34);
