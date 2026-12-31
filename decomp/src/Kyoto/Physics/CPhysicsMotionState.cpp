#include "Kyoto/Physics/CPhysicsMotionState.hpp"

CPhysicsMotionState CPhysicsMotionState::NoMovement() {
  return CPhysicsMotionState(CVector3f::skZeroVector, CQuaternion::sNoRotation,
                             CVector3f::skZeroVector, CAxisAngle::ZeroRotation());
}

CTransform4f CPhysicsMotionState::GetTargetTransform() const {
  return NPhysicsUtils::build_transform(mRotation, mTranslation);
}
