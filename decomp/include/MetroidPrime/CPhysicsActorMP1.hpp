#pragma once

#include "Collision/CCollidableObject.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Physics/IPhysicsMoverCollider.hpp"
#include "Kyoto/Physics/NPhysicsTypes.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CMotionStateMP1.hpp"
#include "MetroidPrime/CPhysicsStateMP1.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CCollisionInfoList;
class CCollisionInfoListMP1;
class CCollisionMaterial;
class CPhysicsObject;
class CQuaternion;

struct SMoverData {
  CVector3f mVelocity;
  CAxisAngle mAngularVelocity;
  CVector3f mMomentum;
  CAxisAngle x24_;
  float mMass;

  inline SMoverData(float mass, const CVector3f& velocity = CVector3f::skZeroVector,
                    const CAxisAngle& angularVelocity = CAxisAngle::ZeroRotation(),
                    const CVector3f& momentum = CVector3f::skZeroVector,
                    const CAxisAngle& unk = CAxisAngle::ZeroRotation())
  : mVelocity(velocity)
  , mAngularVelocity(angularVelocity)
  , mMomentum(momentum)
  , x24_(unk)
  , mMass(mass) {}
};
CHECK_SIZEOF(SMoverData, 0x34);

// An actor that moves and collides. Unlike the GameCube game's it has no velocity and forces of
// its own: those are its object's in the CPhysicsWorld, which is why all the functions take the
// state manager. Without an object (before the Registered message, for one) they do nothing and
// give zeros. WR is relative to the world, OR to the actor.
class CPhysicsActorMP1 : public CActorMP1 {
public:
  // An index of the colliders. The names are guesses.
  enum EMovementType { kMT_OnGround, kMT_OffGround, kMT_Stepped, kMT_Swept, kMT_Max = 5 };

  CPhysicsActorMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model,
                   const CMaterialListMP1& material, const CAABox& box, const SMoverData& moverData,
                   const CActorParametersMP1& params, float stepUp, float stepDown);
  ~CPhysicsActorMP1() override;

  void* TypesMatch(int type) const override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void SetActive(bool active) override;
  void PreThink(float dt, CStateManager& mgr) override;
  CVector3f GetOrbitPosition(const CStateManager& mgr) const override;
  CVector3f GetAimPosition(const CStateManager& mgr, float dt) const override;
  void MaterialFilterChanged(CStateManager& mgr) override;
  void MaterialListChanged(CStateManager& mgr) override;
  CTransform4f GetAudioEmitterTransform() const override;
  void EntityGOCTransformChangedCallback(const CEntityGOC& entity) override;
  virtual rstl::ncrc_ptr< CCollidableObject > GetCollisionPrimitive() const;
  virtual CTransform4f GetPrimitiveTransform() const;
  // The first is the GameCube game's and gets its kind of collisions, the second the new ones.
  virtual void CollidedWith(const TUniqueId& id, const CCollisionInfoListMP1& list,
                            CStateManager& mgr);
  virtual void CollidedWithNew(CStateManager& mgr, const CCollisionInfoList& list);
  virtual float GetStepDownHeight() const;
  virtual float GetStepUpHeight() const;
  virtual float GetWeight(const CStateManager& mgr) const;
  virtual bool IsPhysicsObjectActive(const CStateManager& mgr) const;

  // The object in the physics world.
  CPhysicsObject* PhysicsObject(CStateManager& mgr);
  const CPhysicsObject* GetPhysicsObject(const CStateManager& mgr) const;
  void SetupPhysicsObject(CStateManager& mgr);
  void InhibitPhysicsObjectCreation(bool inhibit);
  void SetPhysicsActive(CStateManager& mgr, bool active);
  void SetPhysicsObjectActive(CStateManager& mgr, bool active);
  void SetMovementType(CStateManager& mgr, EMovementType type);
  void PrePhysicsUpdate(CStateManager& mgr, float dt);
  void PostPhysicsUpdate(CStateManager& mgr, float dt);

  // What it collides with.
  CCollisionMaterial TranslateMaterialList(const CMaterialListMP1& list) const;
  CCollisionMaterial GetCollisionMaterial(const CStateManager& mgr) const;
  void SetCollisionMaterial(CStateManager& mgr, const CCollisionMaterial& material);
  rstl::ncrc_ptr< CCollidableObject > GetCollisionObject(const CStateManager& mgr) const;
  void SetCollisionObject(CStateManager& mgr, const rstl::ncrc_ptr< CCollidableObject >& object);
  const CAABox& GetBaseBoundingBox() const;
  CAABox GetBoundingBox() const;
  void SetBoundingBox(CStateManager& mgr, const CAABox& box);
  CAABox GetMotionVolume(const CStateManager& mgr, float dt) const;
  void MoveCollisionPrimitive(CStateManager& mgr, const CVector3f& offset);
  CVector3f GetPrimitiveOffset() const;
  void SetPrimitiveOffset(const CVector3f& offset);
  void SetStepDownHeight(float height);
  void SetStepUpHeight(float height);
  void SetCoefficientOfRestitutionModifier(float modifier);
  float GetCoefficientOfRestitutionModifier() const;
  void SetCollisionAccuracyModifier(float modifier);
  float GetCollisionAccuracyModifier() const;
  void SetMaxVelocityAfterCollision(float velocity);
  float GetMaxVelocityAfterCollision() const;

  // Forces and impulses.
  void ApplyImpulseWR(CStateManager& mgr, const CVector3f& impulse,
                      const CAxisAngle& angularImpulse);
  void ApplyAngularImpulseWR(CStateManager& mgr, const CAxisAngle& angularImpulse);
  void ApplyTorqueWR(CStateManager& mgr, const CVector3f& torque);
  void ApplyTorqueOR(CStateManager& mgr, const CVector3f& torque);
  void ApplyForceWR(CStateManager& mgr, const CVector3f& force, const CAxisAngle& torque);
  void ApplyImpulseOR(CStateManager& mgr, const CVector3f& impulse,
                      const CAxisAngle& angularImpulse);
  void ApplyForceOR(CStateManager& mgr, const CVector3f& force, const CAxisAngle& torque);
  void Stop(CStateManager& mgr);
  void ClearForcesAndTorques(CStateManager& mgr);
  void ClearImpulses(CStateManager& mgr);
  void UseCollisionImpulses(CStateManager& mgr);
  const CVector3f& GetForceWR(const CStateManager& mgr) const;
  void SetForceWR(CStateManager& mgr, const CVector3f& force);
  const CVector3f& GetConstantForceWR(const CStateManager& mgr) const;
  void SetConstantForceWR(CStateManager& mgr, const CVector3f& force);
  CVector3f GetTotalForceWR(const CStateManager& mgr) const;
  const CAxisAngle& GetTorqueWR(const CStateManager& mgr) const;
  void SetTorqueWR(CStateManager& mgr, const CAxisAngle& torque);
  CAxisAngle GetTorqueOR(const CStateManager& mgr) const;
  void SetTorqueOR(CStateManager& mgr, const CAxisAngle& torque);
  const CVector3f& GetImpulseWR(const CStateManager& mgr) const;
  void SetImpulseWR(CStateManager& mgr, const CVector3f& impulse);
  const CAxisAngle& GetAngularImpulseWR(const CStateManager& mgr) const;
  void SetAngularImpulseWR(CStateManager& mgr, const CAxisAngle& impulse);
  CAxisAngle GetAngularImpulseOR(const CStateManager& mgr) const;
  void SetAngularImpulseOR(CStateManager& mgr, const CAxisAngle& impulse);

  // Velocity.
  float GetMass(const CStateManager& mgr) const;
  void SetMass(CStateManager& mgr, float mass);
  void SetInertiaTensorScalar(CStateManager& mgr, float inertia);
  CVector3f GetMomentOfInertiaWR(const CStateManager& mgr) const;
  const CVector3f& GetVelocityWR(const CStateManager& mgr) const;
  void SetVelocityWR(CStateManager& mgr, const CVector3f& velocity);
  void SetVelocityOR(CStateManager& mgr, const CVector3f& velocity);
  float GetSpeed(const CStateManager& mgr) const;
  CVector3f GetMomentumWR(const CStateManager& mgr) const;
  void SetMomentumWR(CStateManager& mgr, const CVector3f& momentum);
  CVector3f GetPreviousMomentumWR(const CStateManager& mgr) const;
  const CAxisAngle& GetAngularVelocityWR(const CStateManager& mgr) const;
  void SetAngularVelocityWR(CStateManager& mgr, const CAxisAngle& velocity);
  CAxisAngle GetAngularVelocityOR(const CStateManager& mgr) const;
  void SetAngularVelocityOR(CStateManager& mgr, const CAxisAngle& velocity);
  CAxisAngle GetAngularMomentumWR(const CStateManager& mgr) const;
  void SetAngularMomentumWR(CStateManager& mgr, const CAxisAngle& momentum);
  CAxisAngle GetAngularMomentumOR(const CStateManager& mgr) const;
  void SetAngularMomentumOR(CStateManager& mgr, const CAxisAngle& momentum);
  CVector3f CalculateNewVelocityWR_UsingImpulses(const CStateManager& mgr) const;
  CVector3f CalculateNextFrameVelocityWR(const CStateManager& mgr) const;

  // Motion.
  CPhysicsStateMP1 GetPhysicsState(const CStateManager& mgr) const;
  void SetPhysicsState(CStateManager& mgr, const CPhysicsStateMP1& state);
  CMotionStateMP1 GetMotionState(const CStateManager& mgr) const;
  void SetMotionState(CStateManager& mgr, const CMotionStateMP1& state);
  void AddMotionState(CStateManager& mgr, const CMotionStateMP1& state);
  // How far it gets in the given time.
  CMotionStateMP1 PredictMotion(const CStateManager& mgr, float dt) const;
  CMotionStateMP1 PredictLinearMotion(const CStateManager& mgr, float dt) const;
  CMotionStateMP1 PredictAngularMotion(const CStateManager& mgr, float dt) const;
  CMotionStateMP1 PredictMotion_Internal(const CStateManager& mgr, float dt) const;
  bool WillMove(const CStateManager& mgr);
  void MoveToWR(CStateManager& mgr, const CVector3f& position, float dt);
  void MoveInOneFrameWR(CStateManager& mgr, const CVector3f& position, float dt);
  void MoveToOR(CStateManager& mgr, const CVector3f& offset, float dt);
  void MoveInOneFrameOR(CStateManager& mgr, const CVector3f& offset, float dt);
  void RotateToOR(CStateManager& mgr, const CQuaternion& rotation, float dt);
  void RotateInOneFrameOR(CStateManager& mgr, const CQuaternion& rotation, float dt);
  CVector3f GetMoveToORImpulseWR(const CStateManager& mgr, const CVector3f& offset, float dt) const;
  CAxisAngle GetRotateToORAngularMomentumWR(const CStateManager& mgr, const CQuaternion& rotation,
                                            float dt) const;

  // The game inlines these; the names are the GameCube game's.
  inline TPhysicsObjectId GetPhysicsObjectId() const { return mPhysicsObjectId; }
  inline const CMotionStateMP1& GetLastNonCollidingState() const { return mLastNonCollidingState; }
  inline void SetLastNonCollidingState(const CMotionStateMP1& state) {
    mLastNonCollidingState = state;
  }
  inline const rstl::optional_object< CVector3f >& GetLastFloorPlaneNormal() const {
    return mLastFloorPlaneNormal;
  }
  inline void SetLastFloorPlaneNormal(const rstl::optional_object< CVector3f >& normal) {
    mLastFloorPlaneNormal = normal;
  }
  inline EMovementType GetMovementType() const { return mMovementType; }
  inline bool GetPhysicsActive() const { return mPhysicsActive; }
  // Creatures set it when they are ready, as the GameCube game's SetAngularEnabled() did.
  inline void SetAngularDisabled(bool disabled) { mAngularDisabled = disabled; }
  inline void Set_x31f(bool set) { x31f_ = set; }
  inline void SetX31d(bool dynamic) { x31d_ = dynamic; }

  static const float kGravityAccel;

protected:
  // Between the player and others: how the GameCube game resolved collisions. "Ship1" is from the
  // names of the game's functions.
  bool Ship1_ShouldResolveCollisionForObject(const CPhysicsActorMP1& other) const;
  void Ship1_ResolveCollisionVsObject(const CVector3f& previousVelocity, CPhysicsActorMP1& other,
                                      const CVector3f& normal, CStateManager& mgr, float limit);

private:
  static float Ship1_CollisionImpulseFiniteVsFinite(float mass0, float mass1, float velNormDot,
                                                    float restitution, float limit);
  static float Ship1_CollisionImpulseFiniteVsInfinite(float mass, float velNormDot,
                                                      float restitution, float limit);
  void TranslateToOldCollidedWith(CStateManager& mgr, const CCollisionInfoList& list);

  TGOCSlotHandleMemFun< CGameObjectComponent, CStateManager&, const float > mPrePhysicsUpdate;
  TGOCSlotHandleMemFun< CGameObjectComponent, CStateManager&, const float > mPostPhysicsUpdate;
  TPhysicsObjectId mPhysicsObjectId;
  bool mTransformChanged; // since the last update, by someone else
  rstl::reserved_vector< rstl::rc_ptr< IPhysicsMoverCollider >, kMT_Max > mMoverColliders;
  EMovementType mMovementType;
  SMoverData mMoverData;
  bool mPhysicsActive;
  bool mAngularDisabled; // guess
  bool mHasMass;
  bool mStatic;
  bool mActiveChanged;
  bool x31d_; // a CScriptActorMP1 that has it is a dynamic object
  bool mInhibitPhysicsObject;
  bool x31f_; // for the CPhysicsGroundMoverCollider
  CAABox mBaseBoundingBox;
  rstl::ncrc_ptr< CCollidableObject > mCollisionPrimitive;
  CVector3f mPrimitiveOffset;
  CMotionStateMP1 mLastNonCollidingState;
  rstl::optional_object< CVector3f > mLastFloorPlaneNormal;
  float mMaxVelocityAfterCollision;
  float mStepUpHeight;
  float mStepDownHeight;
  float mRestitutionModifier;
  float mCollisionAccuracyModifier;
  uint mNumTicksStuck; // from the GameCube game's order
  uint mNumTicksPartialUpdate;

  friend struct SPhysicsActorMP1Layout;
  friend class CCollisionActorManagerMP1; // resolves a collision with the player
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SPhysicsActorMP1Layout {
  CHECK_OFFSETOF(CPhysicsActorMP1, mPrePhysicsUpdate, 0x200);
  CHECK_OFFSETOF(CPhysicsActorMP1, mPhysicsObjectId, 0x280);
  CHECK_OFFSETOF(CPhysicsActorMP1, mMoverColliders, 0x288);
  CHECK_OFFSETOF(CPhysicsActorMP1, mMovementType, 0x2e0);
  CHECK_OFFSETOF(CPhysicsActorMP1, mPhysicsActive, 0x318);
  CHECK_OFFSETOF(CPhysicsActorMP1, mBaseBoundingBox, 0x320);
  CHECK_OFFSETOF(CPhysicsActorMP1, mCollisionPrimitive, 0x338);
  CHECK_OFFSETOF(CPhysicsActorMP1, mPrimitiveOffset, 0x348);
  CHECK_OFFSETOF(CPhysicsActorMP1, mLastNonCollidingState, 0x354);
  CHECK_OFFSETOF(CPhysicsActorMP1, mLastFloorPlaneNormal, 0x388);
  CHECK_OFFSETOF(CPhysicsActorMP1, mMaxVelocityAfterCollision, 0x398);
  CHECK_OFFSETOF(CPhysicsActorMP1, mNumTicksPartialUpdate, 0x3b0);
};
#pragma clang diagnostic pop
CHECK_SIZEOF(CPhysicsActorMP1, 0x3c0);
