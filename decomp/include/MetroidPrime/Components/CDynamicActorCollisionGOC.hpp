#pragma once

#include "Collision/CCollisionMaterial.hpp"
#include "Kyoto/Physics/CPhysicsSteppedMoverCollider.hpp"
#include "Kyoto/Physics/NPhysicsTypes.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IPhysicsGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDynamicActorCollision.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/Typedefs/DynamicPhysicsPrimitive/IDynamicPhysicsPrimitive.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CCollidableObject;
class CPhysicsObject;
class CQuaternion;
class ICollisionFilter;

class CDynamicActorCollisionGOC final : public IPhysicsGOC {
public:
  COMPONENT_CASTS(CDynamicActorCollisionGOC);

  CDynamicActorCollisionGOC(SGOComponentInfo& info);
  ~CDynamicActorCollisionGOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;
  const CPhysicsObject* GetPhysicsObject(const CStateManager& mgr) const override;
  CPhysicsObject* PhysicsObject(CStateManager& mgr) override;
  // Tells the other side of a collision about it.
  void SendReciprocalCollidedWith(CStateManager& mgr, const CCollisionInfoList& list) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg);

  // Which of the colliders moves it: 0 along the ground, 1 when it jumps or falls, 2 and 3 only when asked for.
  enum EMovementType { kMT_Unknown0, kMT_Unknown1, kMT_Unknown2, kMT_Unknown3 };
  void SetMovementType(CStateManager& mgr, EMovementType type);

  void PostPhysicsUpdate(CStateManager& mgr, float dt);
  void PrePhysicsUpdate(CStateManager& mgr, float dt);
  void TransformChangedExternally(const CEntityGOC& entity);

  void MoveInOneFrameWR(CStateManager& mgr, const CVector3f& position);
  void MoveToWR_OverrideVelocity(CStateManager& mgr, const CVector3f& position);
  bool IsOnGroundCollision(const CStateManager& mgr) const;
  float GetCachedFallSpeed() const;
  float GetGravitationalAcceleration() const;
  float GetStepUpDistance() const;
  CVector3f GetWeight() const; // the force
  rstl::single_ptr< ISlot > AddCollidedWithCallback(
      TFunctorR< void, CStateManager&, CDynamicActorCollisionGOC&, const CCollisionInfoList& > callback);
  void ScaleCollider(float scale);
  CCollisionMaterial GetCollisionMaterial(const CStateManager& mgr) const;
  void SetCollisionMaterial(CStateManager& mgr, const CCollisionMaterial& material);
  const ICollisionFilter* GetCollisionFilter(const CStateManager& mgr) const;
  void SetCollisionFilter(CStateManager& mgr, const rstl::rc_ptr< ICollisionFilter >& filter);
  void ResetGravity(CStateManager& mgr);
  void ConnectCollisionMaterialChangedFunctor(
      const TFunctorR< void, CStateManager&, const CCollisionMaterial& >& functor);
  void ConnectCollisionFilterChangedFunctor(
      const TFunctorR< void, CStateManager&, const rstl::rc_ptr< ICollisionFilter >& >& functor);
  rstl::single_ptr< ISlot > AddPostUpdateCallback(
      TFunctorR< void, CStateManager&, CDynamicActorCollisionGOC&, const float > callback);
  rstl::single_ptr< ISlot > AddMovementTypeChangedCallback(
      TFunctorR< void, CStateManager&, CDynamicActorCollisionGOC& > callback);

  void Reset(CStateManager& mgr);
  void RestoreDefaultCollisionMaterial(CStateManager& mgr);
  void ResetMovementType(CStateManager& mgr);
  TUniqueId GetTouchableId(const CStateManager& mgr) const;
  rstl::single_ptr< ISlot > AddPreUpdateCallback(
      TFunctorR< void, CStateManager&, CDynamicActorCollisionGOC& > callback);
  void SetGroundCheckCallback(const CPhysicsSteppedMoverCollider::ground_check& callback);
  void SetGroundReaction(CPhysicsSteppedMoverCollider::EGroundReaction reaction);
  void SetInAirImpactResponseCallback(CPhysicsSteppedMoverCollider::impact_response callback);
  void ConnectOverrideAddForceFunctor(
      const TFunctorR< bool, CStateManager&, const CVector3f&, const TUniqueId >& functor);
  bool IsOnAnyFloorCollision(const CStateManager& mgr) const;
  bool IsOnlyOnGroundCollision(const CStateManager& mgr) const;
  bool IsOnBouncyFloorCollision(const CStateManager& mgr) const;
  bool TryGetOnBouncyFloorCollision(const CStateManager& mgr, TUniqueId& id) const;
  bool IsOnAnyWallCollision(const CStateManager& mgr) const;
  int GetSurfaceMovementBehavior(CStateManager& mgr) const; // always 0
  TPhysicsObjectId GetFirstOnGroundCollisionForObjectType(CStateManager& mgr, NPhysicsTypes::EObjectType type) const;
  void RotateInOneFrameWR(CStateManager& mgr, const CQuaternion& rotation);
  void RotateInOneFrameOR(CStateManager& mgr, const CQuaternion& rotation);
  void AddMomentumlessImpulse(CStateManager& mgr, const CVector3f& impulse);
  void AddForce(CStateManager& mgr, const CVector3f& force, TUniqueId from);
  rstl::rc_ptr< const ICollisionFilter > GetCollisionFilterConstPtr(const CStateManager& mgr) const;
  void SetCollisionObject(CStateManager& mgr, rstl::ncrc_ptr< CCollidableObject > object);
  float GetMass() const;
  float GetStepDownDistance() const;
  TAreaId GetLastCollidedArea(const CStateManager& mgr) const;
  float GetPrimitiveShapeRadius() const;

  // The game inlines these; the names are guesses.
  inline const SLdrDynamicActorCollision& GetProperties() const {
    return *static_cast< const SLdrDynamicActorCollision* >(mProperties.get());
  }
  inline int GetFramesInAir() const { return mMovementType; } // 0 on the ground
  inline float GetTimeOnGround() const { return mTimeInMovementType; }

private:
  void SetupPhysicsObject(CStateManager& mgr);
  void UpdateTouchableBounds(CStateManager& mgr, const CPhysicsObject& object);
  void EntityLoaded_SharedWithGenerationReset(CStateManager& mgr);

  // The game inlines these; the names are guesses.
  inline const CPhysicsObject* Object(const CStateManager& mgr) const;
  inline CPhysicsObject* Object(CStateManager& mgr) {
    return const_cast< CPhysicsObject* >(static_cast< const CDynamicActorCollisionGOC* >(this)->Object(mgr));
  }
  inline CPhysicsSteppedMoverCollider& SteppedCollider(EMovementType type) {
    return static_cast< CPhysicsSteppedMoverCollider& >(*mColliders[type]);
  }

  TFrameSignal::slot mPrePhysicsUpdateSlot;
  TFrameSignal::slot mPostPhysicsUpdateSlot;
  TTransformSignal::slot mTransformChangedExternallySlot;
  rstl::auto_ptr< IDynamicPhysicsPrimitive > mPrimitive;
  TPhysicsObjectId mPhysicsObjectId;
  rstl::rc_ptr< CCollidableObject > x118_; // nobody sets it; its type is a guess
  rstl::reserved_vector< rstl::rc_ptr< IPhysicsMoverCollider >, 4 > mColliders; // by EMovementType
  EMovementType mMovementType;
  float mTimeInMovementType;
  TSignalR< void, CStateManager&, CDynamicActorCollisionGOC&, const CCollisionInfoList& > mCollidedWithSignal;
  TSignalR< void, CStateManager&, CDynamicActorCollisionGOC& > mPreUpdateSignal;
  TSignalR< void, CStateManager&, CDynamicActorCollisionGOC&, const float > mPostUpdateSignal;
  TSignalR< void, CStateManager&, CDynamicActorCollisionGOC& > mMovementTypeChangedSignal;
  rstl::vector< TFunctorR< void, CStateManager&, const CCollisionMaterial& > > mCollisionMaterialChanged;
  rstl::vector< TFunctorR< void, CStateManager&, const rstl::rc_ptr< ICollisionFilter >& > > mCollisionFilterChanged;
  TFunctorR< bool, CStateManager&, const CVector3f&, const TUniqueId > mOverrideAddForce;
  int mGroundReaction; // -1 when nobody chose one
  TOptionalFunctor< CPhysicsSteppedMoverCollider::ground_check > mGroundCheck;
  TOptionalFunctor< CPhysicsSteppedMoverCollider::impact_response > mInAirImpactResponse;
  float mCachedFallSpeed;
  bool mTransformChanged; // by somebody else than the physics
};
CHECK_SIZEOF(CDynamicActorCollisionGOC, 0x2c0);
