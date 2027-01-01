#include "Kyoto/Physics/CPhysicsState.hpp"

#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Physics/CPhysicsMotionState.hpp"

// Smaller changes than these are dropped.
static const double kTranslationEpsilon = 1.1920928955078125e-07;
static const float kMotionEpsilon = 1.1920929e-07f;
static const float kEpsilon = 0.0001f;
static const float kFloatEpsilon = 0.00001f;

CPhysicsState::CPhysicsState(
    float mass, const CVector3f& translation, const CQuaternion& rotation,
    const CVector3f& previousTranslation, const CQuaternion& previousRotation,
    const CVector3f& previousVelocity, const CVector3f& velocity, const CAxisAngle& angularVelocity,
    const CVector3f& impulse, const CAxisAngle& angularImpulse,
    const CVector3f& momentumlessImpulse, const CAxisAngle& momentumlessAngularImpulse,
    const CVector3f& force, const CAxisAngle& torque, const CVector3f& constantForce,
    const CAxisAngle& constantTorque, const CVector3f& momentOfInertia,
    const CVector3f& centerOfGravity, float restitution, float kineticFriction,
    float groundVelocityDamp, const CVector3f& riderVelocity, ECanBeRidden canBeRidden,
    EObjectState objectState, EObjectActivationState activationState,
    const CCollisionMaterial& material, rstl::ncrc_ptr< CCollidableObject > collisionObject,
    const rstl::rc_ptr< IPhysicsMovementIntegrator >& integrator,
    const rstl::rc_ptr< IPhysicsMoverCollider >& moverCollider,
    const rstl::rc_ptr< ICollisionFilter >& filter,
    const rstl::rc_ptr< IPhysicsCollisionResultFilter >& resultFilter)
: mActivationState(activationState)
, mChangeFlags(0)
, mRiderFrameCount(0)
, mMass(mass)
, mTranslation(translation)
, mRotation(rotation)
, mPreviousTranslation(previousTranslation)
, mPreviousRotation(previousRotation)
, mPreviousVelocity(previousVelocity)
, mVelocity(velocity)
, mAngularVelocity(angularVelocity)
, mImpulse(impulse)
, mAngularImpulse(angularImpulse)
, mMomentumlessImpulse(momentumlessImpulse)
, mMomentumlessAngularImpulse(momentumlessAngularImpulse)
, mForce(force)
, mTorque(torque)
, mConstantForce(constantForce)
, mConstantTorque(constantTorque)
, mMomentOfInertia(momentOfInertia)
, mCenterOfGravity(centerOfGravity)
, mRestitution(restitution)
, mKineticFriction(kineticFriction)
, mGroundVelocityDamp(groundVelocityDamp)
, mOrigin(CVector3d::skZeroVector)
, mRiderController(kInvalidPhysicsObjectId)
, mRiderVelocity(riderVelocity)
, mCanBeRidden(canBeRidden == kCBR_Yes)
, mAffectedByTimeDilation(true)
, mObjectState(objectState)
, mCollisionMaterial(material)
, mCollisionObject(collisionObject)
, mMovementIntegrator(integrator)
, mMoverCollider(moverCollider)
, mCollisionFilter(filter)
, mCollisionResultFilter(resultFilter) {
  mCollisionObject->SetMaterial(mCollisionMaterial);
}

void CPhysicsState::SetCollisionMaterial(const CCollisionMaterial& material) {
  mCollisionMaterial = material;
  SetChanged(kSC_CollisionMaterial);
  mCollisionObject->SetMaterial(mCollisionMaterial);
}

void CPhysicsState::SetCollisionObject(const rstl::ncrc_ptr< CCollidableObject >& object) {
  mCollisionObject = object;
  SetChanged(kSC_CollisionObject);
  mCollisionObject->SetMaterial(mCollisionMaterial);
}

void CPhysicsState::SetScriptObjectId(TUniqueId id) {
  mCollisionObject->SetScriptObjectId(id);
  SetChanged(kSC_ScriptObjectId);
}

void CPhysicsState::SetMass(float mass) {
  if (__builtin_fabsf(mMass - mass) < kFloatEpsilon) {
    return;
  }
  mMass = mass;
  SetChanged(kSC_Mass);
}

void CPhysicsState::SetBaseCoefficientOfRestitution(float restitution) {
  if (__builtin_fabsf(mRestitution - restitution) < kFloatEpsilon) {
    return;
  }
  mRestitution = restitution;
  SetChanged(kSC_Restitution);
}

void CPhysicsState::SetBaseGroundVelocityDampFactor(float factor) {
  if (__builtin_fabsf(mGroundVelocityDamp - factor) < kFloatEpsilon) {
    return;
  }
  mGroundVelocityDamp = factor;
  SetChanged(kSC_GroundVelocityDamp);
}

void CPhysicsState::SetBaseCoefficientOfKineticFriction(float friction) {
  if (__builtin_fabsf(mKineticFriction - friction) < kFloatEpsilon) {
    return;
  }
  mKineticFriction = friction;
  SetChanged(kSC_KineticFriction);
}

void CPhysicsState::SetTranslation(const CVector3f& translation) {
  if (!close_enough(mTranslation - mOrigin, CVector3d(translation), kTranslationEpsilon)) {
    mTranslation = CVector3d(translation) + mOrigin;
    SetChanged(kSC_Translation);
  }
}

void CPhysicsState::SetRotation(const CQuaternion& rotation) {
  if (!close_enough(mRotation, rotation, kMotionEpsilon)) {
    mRotation = rotation;
    SetChanged(kSC_Rotation);
  }
}

void CPhysicsState::SetPreviousTranslation(const CVector3f& translation) {
  if (!close_enough(mPreviousTranslation - mOrigin, CVector3d(translation), kTranslationEpsilon)) {
    mPreviousTranslation = CVector3d(translation) + mOrigin;
    SetChanged(kSC_PreviousTranslation);
  }
}

void CPhysicsState::SetPreviousRotation(const CQuaternion& rotation) {
  if (!close_enough(mPreviousRotation, rotation, kMotionEpsilon)) {
    mPreviousRotation = rotation;
    SetChanged(kSC_PreviousRotation);
  }
}

void CPhysicsState::SetPreviousVelocity(const CVector3f& velocity) {
  if (!close_enough(mPreviousVelocity, velocity, kEpsilon)) {
    mPreviousVelocity = velocity;
    SetChanged(kSC_PreviousVelocity);
  }
}

void CPhysicsState::SetVelocity(const CVector3f& velocity) {
  if (!close_enough(mVelocity, velocity, kMotionEpsilon)) {
    mVelocity = velocity;
    SetChanged(kSC_Velocity);
  }
}

void CPhysicsState::SetAngularVelocity(const CAxisAngle& velocity) {
  if (!close_enough(mAngularVelocity, velocity, kMotionEpsilon)) {
    mAngularVelocity = velocity;
    SetChanged(kSC_AngularVelocity);
  }
}

void CPhysicsState::ClearImpulses() {
  SetImpulse(CVector3f::skZeroVector);
  SetAngularImpulse(CAxisAngle::ZeroRotation());
  // Not with SetMomentumlessImpulse, whose epsilon is smaller.
  if (!close_enough(mMomentumlessImpulse, CVector3f::skZeroVector, kEpsilon)) {
    mMomentumlessImpulse = CVector3f::skZeroVector;
    SetChanged(kSC_MomentumlessImpulse);
  }
  SetMomentumlessAngularImpulse(CAxisAngle::ZeroRotation());
}

void CPhysicsState::ClearForces() {
  SetForce(CVector3f::skZeroVector);
  SetTorque(CAxisAngle::ZeroRotation());
}

void CPhysicsState::ClearForcesAndImpulses() {
  ClearImpulses();
  ClearForces();
}

void CPhysicsState::SetImpulse(const CVector3f& impulse) {
  if (!close_enough(mImpulse, impulse, kEpsilon)) {
    mImpulse = impulse;
    SetChanged(kSC_Impulse);
  }
}

void CPhysicsState::AddImpulse(const CVector3f& impulse) {
  if (!close_enough(impulse, CVector3f::skZeroVector, kEpsilon)) {
    mImpulse = impulse + mImpulse;
    SetChanged(kSC_Impulse);
  }
}

void CPhysicsState::SetAngularImpulse(const CAxisAngle& impulse) {
  if (!close_enough(mAngularImpulse, impulse, CAxisAngle::skEpsilon)) {
    mAngularImpulse = impulse;
    SetChanged(kSC_AngularImpulse);
  }
}

void CPhysicsState::AddAngularImpulse(const CAxisAngle& impulse) {
  if (!close_enough(impulse, CAxisAngle::ZeroRotation(), CAxisAngle::skEpsilon)) {
    mAngularImpulse = CAxisAngle(impulse + mAngularImpulse);
    SetChanged(kSC_AngularImpulse);
  }
}

void CPhysicsState::ApplyForce(const CVector3f&, const CVector3f&) {}

void CPhysicsState::SetForce(const CVector3f& force) {
  if (!close_enough(mForce, force, kEpsilon)) {
    mForce = force;
    SetChanged(kSC_Force);
  }
}

void CPhysicsState::AddForce(const CVector3f& force) {
  if (!close_enough(force, CVector3f::skZeroVector, kEpsilon)) {
    mForce = force + mForce;
    SetChanged(kSC_Force);
  }
}

void CPhysicsState::SetTorque(const CAxisAngle& torque) {
  if (!close_enough(mTorque, torque, CAxisAngle::skEpsilon)) {
    mTorque = torque;
    SetChanged(kSC_Torque);
  }
}

void CPhysicsState::AddTorque(const CAxisAngle& torque) {
  if (!close_enough(torque, CAxisAngle::ZeroRotation(), CAxisAngle::skEpsilon)) {
    mTorque = CAxisAngle(torque + mTorque);
    SetChanged(kSC_Torque);
  }
}

void CPhysicsState::SetConstantForce(const CVector3f& force) {
  if (!close_enough(mConstantForce, force, kEpsilon)) {
    mConstantForce = force;
    SetChanged(kSC_ConstantForce);
  }
}

void CPhysicsState::SetConstantTorque(const CAxisAngle& torque) {
  if (!close_enough(mConstantTorque, torque, CAxisAngle::skEpsilon)) {
    mConstantTorque = torque;
    SetChanged(kSC_ConstantTorque);
  }
}

void CPhysicsState::SetMomentOfInertia(CVector3f inertia) {
  if (!close_enough(mMomentOfInertia, inertia, kEpsilon)) {
    mMomentOfInertia = inertia;
    SetChanged(kSC_MomentOfInertia);
  }
}

void CPhysicsState::SetMovementIntegrator(const rstl::rc_ptr< IPhysicsMovementIntegrator >& integrator) {
  mMovementIntegrator = integrator;
  SetChanged(kSC_MovementIntegrator);
}

void CPhysicsState::SetMoverCollider(const rstl::rc_ptr< IPhysicsMoverCollider >& collider) {
  mMoverCollider = collider;
  SetChanged(kSC_MoverCollider);
}

void CPhysicsState::SetCollisionFilter(const rstl::rc_ptr< ICollisionFilter >& filter) {
  mCollisionFilter = filter;
  SetChanged(kSC_CollisionFilter);
}

void CPhysicsState::SetCollisionResultFilter(const rstl::rc_ptr< IPhysicsCollisionResultFilter >& filter) {
  mCollisionResultFilter = filter;
  SetChanged(kSC_CollisionResultFilter);
}

void CPhysicsState::SetCollisionFailsafeFilter(const rstl::rc_ptr< ICollisionFilter >& filter) {
  mCollisionFailsafeFilter = filter;
  SetChanged(kSC_CollisionFailsafeFilter);
}

void CPhysicsState::SetObjectRelativeCenterOfGravity(const CVector3f& center) {
  if (!close_enough(mCenterOfGravity, center, kEpsilon)) {
    mCenterOfGravity = center;
    SetChanged(kSC_CenterOfGravity);
  }
}

void CPhysicsState::SetRiderVelocity(const CVector3f& velocity) {
  if (!close_enough(mRiderVelocity, velocity, kEpsilon)) {
    mRiderVelocity = velocity;
    SetChanged(kSC_RiderVelocity);
  }
}

void CPhysicsState::SetCanBeRidden(bool canBeRidden) {
  if (mCanBeRidden != canBeRidden) {
    mCanBeRidden = canBeRidden;
    SetChanged(kSC_CanBeRidden);
  }
}

void CPhysicsState::SetAffectedByTimeDilation(bool affected) {
  if (mAffectedByTimeDilation != affected) {
    mAffectedByTimeDilation = affected;
    SetChanged(kSC_AffectedByTimeDilation);
  }
}

void CPhysicsState::SetObjectState(EObjectState state) {
  if (mObjectState != state) {
    mObjectState = state;
    SetChanged(kSC_ObjectState);
  }
}

void CPhysicsState::SetRiderController(const TPhysicsObjectId& id) {
  if (id != mRiderController) {
    mRiderController = id;
    SetChanged(kSC_RiderController);
  }
  mRiderFrameCount = id != kInvalidPhysicsObjectId ? 2 : 0;
}

void CPhysicsState::DecayRiderFrameCount() {
  if (mRiderFrameCount <= 0) {
    return;
  }
  --mRiderFrameCount;
  if (mRiderFrameCount == 0) {
    SetRiderController(kInvalidPhysicsObjectId);
  }
}

void CPhysicsState::SetActive(bool active) {
  if (mActivationState != kOAS_Deleted) {
    SetActivationState(EObjectActivationState(active));
  }
}

void CPhysicsState::SetActivationState(EObjectActivationState state) {
  if (mActivationState != state) {
    mActivationState = state;
    SetChanged(kSC_ActivationState);
  }
}

void CPhysicsState::SetDeleted() { SetActivationState(kOAS_Deleted); }

void CPhysicsState::SetMomentumlessImpulse(const CVector3f& impulse) {
  if (!close_enough(mMomentumlessImpulse, impulse, kMotionEpsilon)) {
    mMomentumlessImpulse = impulse;
    SetChanged(kSC_MomentumlessImpulse);
  }
}

void CPhysicsState::AddMomentumlessImpulse(const CVector3f& impulse) {
  if (!close_enough(impulse, CVector3f::skZeroVector, kMotionEpsilon)) {
    mMomentumlessImpulse = impulse + mMomentumlessImpulse;
    SetChanged(kSC_MomentumlessImpulse);
  }
}

void CPhysicsState::SetMomentumlessAngularImpulse(const CAxisAngle& impulse) {
  if (!close_enough(mMomentumlessAngularImpulse, impulse, CAxisAngle::skEpsilon)) {
    mMomentumlessAngularImpulse = impulse;
    SetChanged(kSC_MomentumlessAngularImpulse);
  }
}

void CPhysicsState::AddMomentumlessAngularImpulse(const CAxisAngle& impulse) {
  if (!close_enough(impulse, CAxisAngle::ZeroRotation(), CAxisAngle::skEpsilon)) {
    mMomentumlessAngularImpulse = CAxisAngle(impulse + mMomentumlessAngularImpulse);
    SetChanged(kSC_MomentumlessAngularImpulse);
  }
}

void CPhysicsState::ApplyMotionState(const CPhysicsMotionState& state) {
  SetPreviousTranslation(GetTranslation());
  SetTranslation(state.GetTranslation());
  SetPreviousRotation(mRotation);
  SetRotation(state.GetRotation());
  SetPreviousVelocity(mVelocity);
  SetVelocity(state.GetVelocity());
  SetAngularVelocity(state.GetAngularVelocity());
}

void CPhysicsState::SetLastCollisionInfo(const CCollisionInfoList& info) {
  mLastCollisionInfo = info;
  SetChanged(kSC_LastCollisionInfo);
}

void CPhysicsState::UpdateFrom(const CPhysicsState& other) {
  if (other.mChangeFlags == 0) {
    return;
  }
  for (int i = 0; i < kSC_Max; ++i) {
    const ulong bit = 1ul << i;
    if (other.mChangeFlags < bit) {
      break; // no higher bits
    }
    if ((other.mChangeFlags & bit) == 0) {
      continue;
    }
    switch (i) {
    case kSC_Mass:
      SetMass(other.mMass);
      break;
    case kSC_Translation:
      SetTranslation(other.GetTranslation());
      break;
    case kSC_Rotation:
      SetRotation(other.mRotation);
      break;
    case kSC_PreviousTranslation:
      SetPreviousTranslation(other.GetPreviousTranslation());
      break;
    case kSC_PreviousRotation:
      SetPreviousRotation(other.mPreviousRotation);
      break;
    case kSC_PreviousVelocity:
      SetPreviousVelocity(other.mPreviousVelocity);
      break;
    case kSC_Velocity:
      SetVelocity(other.mVelocity);
      break;
    case kSC_AngularVelocity:
      SetAngularVelocity(other.mAngularVelocity);
      break;
    case kSC_Impulse:
      SetImpulse(other.mImpulse);
      break;
    case kSC_AngularImpulse:
      SetAngularImpulse(other.mAngularImpulse);
      break;
    case kSC_MomentumlessImpulse:
      SetMomentumlessImpulse(other.mMomentumlessImpulse);
      break;
    case kSC_MomentumlessAngularImpulse:
      SetMomentumlessAngularImpulse(other.mMomentumlessAngularImpulse);
      break;
    case kSC_Force:
      SetForce(other.mForce);
      break;
    case kSC_Torque:
      SetTorque(other.mTorque);
      break;
    case kSC_ConstantForce:
      SetConstantForce(other.mConstantForce);
      break;
    case kSC_ConstantTorque:
      SetConstantTorque(other.mConstantTorque);
      break;
    case kSC_MomentOfInertia:
      SetMomentOfInertia(other.mMomentOfInertia);
      break;
    case kSC_CenterOfGravity:
      SetObjectRelativeCenterOfGravity(other.mCenterOfGravity);
      break;
    case kSC_Restitution:
      SetBaseCoefficientOfRestitution(other.mRestitution);
      break;
    case kSC_KineticFriction:
      SetBaseCoefficientOfKineticFriction(other.mKineticFriction);
      break;
    case kSC_GroundVelocityDamp:
      SetBaseGroundVelocityDampFactor(other.mGroundVelocityDamp);
      break;
    case kSC_RiderController:
      SetRiderController(other.mRiderController);
      break;
    case kSC_RiderVelocity:
      SetRiderVelocity(other.mRiderVelocity);
      break;
    case kSC_CanBeRidden:
      SetCanBeRidden(other.mCanBeRidden);
      break;
    case kSC_AffectedByTimeDilation:
      SetAffectedByTimeDilation(other.mAffectedByTimeDilation);
      break;
    case kSC_ObjectState:
      SetObjectState(other.mObjectState);
      break;
    case kSC_ActivationState:
      SetActivationState(other.mActivationState);
      break;
    case kSC_CollisionMaterial:
      SetCollisionMaterial(other.mCollisionMaterial);
      break;
    case kSC_CollisionObject:
      SetCollisionObject(other.mCollisionObject);
      break;
    case kSC_ScriptObjectId:
      SetScriptObjectId(other.mCollisionObject->GetScriptObjectId());
      break;
    case kSC_MovementIntegrator:
      SetMovementIntegrator(other.mMovementIntegrator);
      break;
    case kSC_MoverCollider:
      SetMoverCollider(other.mMoverCollider);
      break;
    case kSC_CollisionFilter:
      SetCollisionFilter(other.mCollisionFilter);
      break;
    case kSC_CollisionResultFilter:
      SetCollisionResultFilter(other.mCollisionResultFilter);
      break;
    case kSC_CollisionFailsafeFilter:
      SetCollisionFailsafeFilter(other.mCollisionFailsafeFilter);
      break;
    case kSC_LastCollisionInfo:
      SetLastCollisionInfo(other.mLastCollisionInfo);
      break;
    }
  }
}

void CPhysicsState::ClearChangeFlags() { mChangeFlags = 0; }

CTransform4f CPhysicsState::GetTransform() const {
  return NPhysicsUtils::build_transform(mRotation, GetTranslation());
}

CTransform4f CPhysicsState::GetTransformWithOffset(const CVector3f& offset) const {
  return NPhysicsUtils::build_transform(mRotation,
                                        (mTranslation + CVector3d(offset)).AsCVector3f());
}
