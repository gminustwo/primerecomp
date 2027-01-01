#pragma once

#include "Collision/CCollidableObject.hpp"
#include "Collision/CCollisionInfoList.hpp"
#include "Collision/CCollisionMaterial.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3d.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/rc_ptr.hpp"
#include "types.h"

class CPhysicsMotionState;
class ICollisionFilter;
class IPhysicsCollisionResultFilter;
class IPhysicsMoverCollider;
class IPhysicsMovementIntegrator;

// Everything about a moving object. There are two of each object's: the game changes one, the
// simulation the other, and UpdateFrom carries over only what changed. New in Remastered.
class CPhysicsState {
public:
  enum ECanBeRidden { kCBR_No, kCBR_Yes };
  enum EObjectState { kOS_OffGround, kOS_OnGround }; // guess, from what the actors do
  enum EObjectActivationState { kOAS_Inactive, kOAS_Active, kOAS_Deleted };

  CPhysicsState(float mass, const CVector3f& translation, const CQuaternion& rotation,
                const CVector3f& previousTranslation, const CQuaternion& previousRotation,
                const CVector3f& previousVelocity, const CVector3f& velocity,
                const CAxisAngle& angularVelocity, const CVector3f& impulse,
                const CAxisAngle& angularImpulse, const CVector3f& momentumlessImpulse,
                const CAxisAngle& momentumlessAngularImpulse, const CVector3f& force,
                const CAxisAngle& torque, const CVector3f& constantForce,
                const CAxisAngle& constantTorque, const CVector3f& momentOfInertia,
                const CVector3f& centerOfGravity, float restitution, float kineticFriction,
                float groundVelocityDamp, const CVector3f& riderVelocity, ECanBeRidden canBeRidden,
                EObjectState objectState, EObjectActivationState activationState,
                const CCollisionMaterial& material,
                rstl::ncrc_ptr< CCollidableObject > collisionObject,
                const rstl::rc_ptr< IPhysicsMovementIntegrator >& integrator,
                const rstl::rc_ptr< IPhysicsMoverCollider >& moverCollider,
                const rstl::rc_ptr< ICollisionFilter >& filter,
                const rstl::rc_ptr< IPhysicsCollisionResultFilter >& resultFilter);

  void SetCollisionMaterial(const CCollisionMaterial& material);
  void SetCollisionObject(const rstl::ncrc_ptr< CCollidableObject >& object);
  void SetScriptObjectId(TUniqueId id);
  void SetMass(float mass);
  void SetBaseCoefficientOfRestitution(float restitution);
  void SetBaseGroundVelocityDampFactor(float factor);
  void SetBaseCoefficientOfKineticFriction(float friction);
  void SetTranslation(const CVector3f& translation);
  void SetRotation(const CQuaternion& rotation);
  void SetPreviousTranslation(const CVector3f& translation);
  void SetPreviousRotation(const CQuaternion& rotation);
  void SetPreviousVelocity(const CVector3f& velocity);
  void SetVelocity(const CVector3f& velocity);
  void SetAngularVelocity(const CAxisAngle& velocity);
  void ClearImpulses();
  void ClearForces();
  void ClearForcesAndImpulses();
  void SetImpulse(const CVector3f& impulse);
  void AddImpulse(const CVector3f& impulse);
  void SetAngularImpulse(const CAxisAngle& impulse);
  void AddAngularImpulse(const CAxisAngle& impulse);
  void ApplyForce(const CVector3f& force, const CVector3f& position); // empty in this build
  void SetForce(const CVector3f& force);
  void AddForce(const CVector3f& force);
  void SetTorque(const CAxisAngle& torque);
  void AddTorque(const CAxisAngle& torque);
  void SetConstantForce(const CVector3f& force);
  void SetConstantTorque(const CAxisAngle& torque);
  void SetMomentOfInertia(CVector3f inertia);
  void SetMovementIntegrator(const rstl::rc_ptr< IPhysicsMovementIntegrator >& integrator);
  void SetMoverCollider(const rstl::rc_ptr< IPhysicsMoverCollider >& collider);
  void SetCollisionFilter(const rstl::rc_ptr< ICollisionFilter >& filter);
  void SetCollisionResultFilter(const rstl::rc_ptr< IPhysicsCollisionResultFilter >& filter);
  void SetCollisionFailsafeFilter(const rstl::rc_ptr< ICollisionFilter >& filter);
  void SetObjectRelativeCenterOfGravity(const CVector3f& center);
  void SetRiderVelocity(const CVector3f& velocity);
  void SetCanBeRidden(bool canBeRidden);
  void SetAffectedByTimeDilation(bool affected);
  void SetObjectState(EObjectState state);
  void SetRiderController(const TPhysicsObjectId& id);
  void DecayRiderFrameCount();
  void SetActive(bool active);
  void SetActivationState(EObjectActivationState state);
  void SetDeleted();
  void SetMomentumlessImpulse(const CVector3f& impulse);
  void AddMomentumlessImpulse(const CVector3f& impulse);
  void SetMomentumlessAngularImpulse(const CAxisAngle& impulse);
  void AddMomentumlessAngularImpulse(const CAxisAngle& impulse);
  void ApplyMotionState(const CPhysicsMotionState& state);
  void SetLastCollisionInfo(const CCollisionInfoList& info);
  void UpdateFrom(const CPhysicsState& other);
  void ClearChangeFlags();
  CTransform4f GetTransform() const;
  CTransform4f GetTransformWithOffset(const CVector3f& offset) const;

  inline EObjectActivationState GetActivationState() const { return mActivationState; }
  inline bool HasActivationStateChanged() const {
    return (mChangeFlags >> kSC_ActivationState & 1) != 0;
  }
  inline void SetActivationStateChanged(bool changed) {
    mChangeFlags = (mChangeFlags & ~(1ul << kSC_ActivationState)) |
                   ulong(changed) << kSC_ActivationState;
  }
  inline float GetMass() const { return mMass; }
  inline CVector3f GetTranslation() const { return (mTranslation - mOrigin).AsCVector3f(); }
  inline const CQuaternion& GetRotation() const { return mRotation; }
  // From another origin: the names are guesses.
  inline CVector3f GetTranslationWithOffset(const CVector3f& offset) const {
    return (mTranslation + CVector3d(offset)).AsCVector3f();
  }
  inline CVector3f GetPreviousTranslationWithOffset(const CVector3f& offset) const {
    return (mPreviousTranslation + CVector3d(offset)).AsCVector3f();
  }
  inline CVector3f GetPreviousTranslation() const {
    return (mPreviousTranslation - mOrigin).AsCVector3f();
  }
  inline const CQuaternion& GetPreviousRotation() const { return mPreviousRotation; }
  inline const CVector3f& GetPreviousVelocity() const { return mPreviousVelocity; }
  inline const CVector3f& GetVelocity() const { return mVelocity; }
  inline const CAxisAngle& GetAngularVelocity() const { return mAngularVelocity; }
  inline const CVector3f& GetImpulse() const { return mImpulse; }
  inline const CAxisAngle& GetAngularImpulse() const { return mAngularImpulse; }
  inline const CVector3f& GetMomentumlessImpulse() const { return mMomentumlessImpulse; }
  inline const CAxisAngle& GetMomentumlessAngularImpulse() const {
    return mMomentumlessAngularImpulse;
  }
  inline const CVector3f& GetForce() const { return mForce; }
  inline const CAxisAngle& GetTorque() const { return mTorque; }
  inline const CVector3f& GetConstantForce() const { return mConstantForce; }
  inline const CAxisAngle& GetConstantTorque() const { return mConstantTorque; }
  inline const CVector3f& GetMomentOfInertia() const { return mMomentOfInertia; }
  inline EObjectState GetObjectState() const { return mObjectState; }
  inline const TPhysicsObjectId& GetRiderController() const { return mRiderController; }
  inline const CCollisionMaterial& GetCollisionMaterial() const { return mCollisionMaterial; }
  inline const rstl::ncrc_ptr< CCollidableObject >& GetCollisionObject() const {
    return mCollisionObject;
  }
  inline const rstl::rc_ptr< IPhysicsMovementIntegrator >& GetMovementIntegrator() const {
    return mMovementIntegrator;
  }
  inline const rstl::rc_ptr< IPhysicsMoverCollider >& GetMoverCollider() const {
    return mMoverCollider;
  }
  inline const CCollisionInfoList& GetLastCollisionInfo() const { return mLastCollisionInfo; }
  inline const rstl::rc_ptr< ICollisionFilter >& GetCollisionFilter() const { return mCollisionFilter; }
  inline float GetRestitution() const { return mRestitution; }
  inline float GetKineticFriction() const { return mKineticFriction; }
  inline float GetGroundVelocityDamp() const { return mGroundVelocityDamp; }
  inline const CVector3f& GetRiderVelocity() const { return mRiderVelocity; }
  inline bool CanBeRidden() const { return mCanBeRidden; }
  inline bool IsAffectedByTimeDilation() const { return mAffectedByTimeDilation; }
  inline const rstl::rc_ptr< IPhysicsCollisionResultFilter >& GetCollisionResultFilter() const {
    return mCollisionResultFilter;
  }
  inline const rstl::rc_ptr< ICollisionFilter >& GetCollisionFailsafeFilter() const { return mCollisionFailsafeFilter; }
  inline const CVector3d& GetOrigin() const { return mOrigin; }
  inline void SetOrigin(const CVector3f& origin) { mOrigin = CVector3d(origin); }
  // For more collisions than there are: marks them as changed.
  inline CCollisionInfoList& LastCollisionInfo() {
    SetChanged(kSC_LastCollisionInfo);
    return mLastCollisionInfo;
  }
  // For a while of changes: MarkLastCollisionInfo before and after it says that they are new, if there are any.
  inline CCollisionInfoList& WorkingLastCollisionInfo() { return mLastCollisionInfo; }
  inline void MarkLastCollisionInfo() {
    if (!mLastCollisionInfo.GetInfos().empty()) {
      SetChanged(kSC_LastCollisionInfo);
    }
  }
  inline void ClearLastCollisionInfo() {
    if (!mLastCollisionInfo.GetInfos().empty()) {
      mLastCollisionInfo.Clear();
      SetChanged(kSC_LastCollisionInfo);
    }
  }
  // Goes on without an origin: the collisions' points move, the rest is from the origin anyway.
  inline void ClearOrigin() {
    mLastCollisionInfo.MovePoints(mOrigin.AsCVector3f());
    SetOrigin(CVector3f::skZeroVector);
  }

private:
  // Bits of mChangeFlags, in the order UpdateFrom goes through them.
  enum EStateChange {
    kSC_Mass,
    kSC_Translation,
    kSC_Rotation,
    kSC_PreviousTranslation,
    kSC_PreviousRotation,
    kSC_PreviousVelocity,
    kSC_Velocity,
    kSC_AngularVelocity,
    kSC_Impulse,
    kSC_AngularImpulse,
    kSC_MomentumlessImpulse,
    kSC_MomentumlessAngularImpulse,
    kSC_Force,
    kSC_Torque,
    kSC_ConstantForce,
    kSC_ConstantTorque,
    kSC_MomentOfInertia,
    kSC_CenterOfGravity,
    kSC_Restitution,
    kSC_KineticFriction,
    kSC_GroundVelocityDamp,
    kSC_RiderController,
    kSC_RiderVelocity,
    kSC_CanBeRidden,
    kSC_AffectedByTimeDilation,
    kSC_ObjectState,
    kSC_ActivationState,
    kSC_CollisionMaterial,
    kSC_CollisionObject,
    kSC_ScriptObjectId,
    kSC_MovementIntegrator,
    kSC_MoverCollider,
    kSC_CollisionFilter,
    kSC_CollisionResultFilter,
    kSC_CollisionFailsafeFilter,
    kSC_LastCollisionInfo,
    kSC_Max
  };

  inline void SetChanged(EStateChange change) { mChangeFlags |= 1ul << change; }

  EObjectActivationState mActivationState;
  ulong mChangeFlags;
  int mRiderFrameCount; // updates until the rider controller is forgotten
  float mMass;
  CVector3d mTranslation; // from mOrigin
  CQuaternion mRotation;
  CVector3d mPreviousTranslation;
  CQuaternion mPreviousRotation;
  CVector3f mPreviousVelocity;
  CVector3f mVelocity;
  CAxisAngle mAngularVelocity;
  CVector3f mImpulse;
  CAxisAngle mAngularImpulse;
  CVector3f mMomentumlessImpulse; // moves the object for one update only
  CAxisAngle mMomentumlessAngularImpulse;
  CVector3f mForce;
  CAxisAngle mTorque;
  CVector3f mConstantForce;
  CAxisAngle mConstantTorque;
  CVector3f mMomentOfInertia;
  CVector3f mCenterOfGravity;
  float mRestitution;
  float mKineticFriction;
  float mGroundVelocityDamp;
  CVector3d mOrigin;
  TPhysicsObjectId mRiderController;
  CVector3f mRiderVelocity;
  bool mCanBeRidden;
  bool mAffectedByTimeDilation;
  EObjectState mObjectState;
  CCollisionMaterial mCollisionMaterial;
  rstl::ncrc_ptr< CCollidableObject > mCollisionObject;
  rstl::rc_ptr< IPhysicsMovementIntegrator > mMovementIntegrator;
  rstl::rc_ptr< IPhysicsMoverCollider > mMoverCollider;
  rstl::rc_ptr< ICollisionFilter > mCollisionFilter;
  rstl::rc_ptr< IPhysicsCollisionResultFilter > mCollisionResultFilter;
  rstl::rc_ptr< ICollisionFilter > mCollisionFailsafeFilter;
  CCollisionInfoList mLastCollisionInfo;

  friend struct SPhysicsStateLayout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SPhysicsStateLayout {
  CHECK_OFFSETOF(CPhysicsState, mTranslation, 0x18);
  CHECK_OFFSETOF(CPhysicsState, mVelocity, 0x74);
  CHECK_OFFSETOF(CPhysicsState, mForce, 0xbc);
  CHECK_OFFSETOF(CPhysicsState, mRestitution, 0x104);
  CHECK_OFFSETOF(CPhysicsState, mOrigin, 0x110);
  CHECK_OFFSETOF(CPhysicsState, mRiderController, 0x128);
  CHECK_OFFSETOF(CPhysicsState, mCollisionMaterial, 0x140);
  CHECK_OFFSETOF(CPhysicsState, mCollisionObject, 0x158);
  CHECK_OFFSETOF(CPhysicsState, mLastCollisionInfo, 0x1b8);
};
#pragma clang diagnostic pop
CHECK_SIZEOF(CPhysicsState, 0x10b8);
