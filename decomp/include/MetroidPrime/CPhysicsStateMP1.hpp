#pragma once

#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

// Everything about a CPhysicsActorMP1's motion, to be put back later.
class CPhysicsStateMP1 {
public:
  inline CPhysicsStateMP1(const CVector3f& translation, const CQuaternion& orientation,
                          const CVector3f& momentum, const CAxisAngle& angularVelocity,
                          const CVector3f& constantForce, const CVector3f& force,
                          const CVector3f& impulse, const CAxisAngle& torque,
                          const CAxisAngle& angularImpulse)
  : mTranslation(translation)
  , mOrientation(orientation)
  , mMomentum(momentum)
  , mAngularVelocity(angularVelocity)
  , mConstantForce(constantForce)
  , mForce(force)
  , mImpulse(impulse)
  , mTorque(torque)
  , mAngularImpulse(angularImpulse) {}

  inline const CVector3f& GetTranslation() const { return mTranslation; }
  inline void SetTranslation(const CVector3f& translation) { mTranslation = translation; }
  inline const CQuaternion& GetOrientation() const { return mOrientation; }
  inline const CVector3f& GetMomentumWR() const { return mMomentum; }
  inline const CAxisAngle& GetAngularVelocityWR() const { return mAngularVelocity; }
  inline const CVector3f& GetConstantForceWR() const { return mConstantForce; }
  inline const CVector3f& GetForceWR() const { return mForce; }
  inline const CVector3f& GetImpulseWR() const { return mImpulse; }
  inline const CAxisAngle& GetTorqueWR() const { return mTorque; }
  inline const CAxisAngle& GetAngularImpulseWR() const { return mAngularImpulse; }

private:
  CVector3f mTranslation;
  CQuaternion mOrientation;
  CVector3f mMomentum;
  CAxisAngle mAngularVelocity;
  CVector3f mConstantForce;
  CVector3f mForce;
  CVector3f mImpulse;
  CAxisAngle mTorque;
  CAxisAngle mAngularImpulse;
};
CHECK_SIZEOF(CPhysicsStateMP1, 0x70);
