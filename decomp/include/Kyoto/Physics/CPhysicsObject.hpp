#pragma once

#include "Kyoto/Physics/CPhysicsState.hpp"
#include "Kyoto/Physics/NPhysicsTypes.hpp"
#include "types.h"

class CPhysicsWorld;

// An object of the physics world, as the game sees it.
class CPhysicsObject {
public:
  enum ERetainPrevious { kRP_No, kRP_Yes };

  CPhysicsObject(const rstl::ncrc_ptr< CCollidableObject >& collisionObject,
                 const CCollisionMaterial& material, NPhysicsTypes::EObjectType type,
                 const rstl::rc_ptr< IPhysicsMovementIntegrator >& integrator,
                 const rstl::rc_ptr< IPhysicsMoverCollider >& moverCollider,
                 const rstl::rc_ptr< ICollisionFilter >& filter,
                 const rstl::rc_ptr< IPhysicsCollisionResultFilter >& resultFilter, float mass,
                 const CVector3f& centerOfGravity, const CVector3f& momentOfInertia,
                 const CTransform4f& xf, const TUniqueId& scriptObjectId, const TAreaId& area,
                 CPhysicsState::EObjectActivationState activationState);

  CAABox PredictMotionBounds(const CPhysicsWorld& world, float dt) const;
  void __SetPhysicsObjectId(const TPhysicsObjectId& id);
  void TeleportObject(const CVector3f& translation, const CQuaternion& rotation,
                      ERetainPrevious retain);
  void TeleportObject(const CVector3f& translation, ERetainPrevious retain);
  void TeleportObject(const CTransform4f& xf, ERetainPrevious retain);
  void ForceScriptObjectIdChange(TUniqueId id);
  CTransform4f GetTransform() const;
  CPhysicsMotionState PredictMotionState(const CPhysicsWorld& world, float dt) const;
  void Stop();
  void SetCollisionObject(rstl::ncrc_ptr< CCollidableObject > object);
  CAABox GetTransformedCollisionBounds() const;
  bool HasRiders(const CPhysicsWorld& world) const;

  inline TPhysicsObjectId GetId() const { return mId; }
  inline TUniqueId GetScriptObjectId() const { return mScriptObjectId; }
  inline TAreaId GetAreaId() const { return mAreaId; }
  inline NPhysicsTypes::EObjectType GetType() const { return mType; }
  inline CPhysicsState& State() { return mState; }
  inline const CPhysicsState& GetState() const { return mState; }

private:
  TPhysicsObjectId mId;
  TUniqueId mScriptObjectId;
  TAreaId mAreaId;
  NPhysicsTypes::EObjectType mType;
  CPhysicsState mState;
};
CHECK_SIZEOF(CPhysicsObject, 0x10c8);
