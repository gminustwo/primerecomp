#pragma once

#include "Kyoto/Physics/CPhysicsSteppedMoverCollider.hpp"
#include "rstl/TSignal.hpp"
#include "types.h"

class CCollisionContact;
class CCollisionImpact;
class CCollisionInfoList;
class CInputStream;
class CPhysicsMotionState;
class CTransform4f;
class CVector3f;

// The player's CPhysicsSteppedMoverCollider.
class CPhysicsSteppedMoverColliderMP1 : public IPhysicsMoverCollider {
public:
  enum EGroundReaction { kGR_Unknown0, kGR_Unknown1 };
  // Whether the object is on the ground.
  typedef TFunctorR< bool, const CPhysicsWorld&, const CPhysicsSimulationObject&, const CPhysicsState&,
                     const CPhysicsMotionState&, const CPhysicsMotionState&,
                     const CCollisionInfoList& >
      ground_check;
  // Gives an impact a velocity and more of its own.
  typedef TFunctorR< void, const CPhysicsWorld&, const TPhysicsObjectId&, const CPhysicsState&,
                     const CTransform4f&, const CCollisionInfoList&, const CCollisionImpact&,
                     CVector3f&, CVector3f&, CVector3f& >
      impact_response;

  CPhysicsSteppedMoverColliderMP1(EGroundReaction reaction, float maxUpVelocity);
  CPhysicsSteppedMoverColliderMP1(CInputStream& in);
  void MoveObject(const CPhysicsWorld& world, CPhysicsSimulationObject& object) const override;
  CAABox PredictMotionBounds(const CPhysicsWorld& world, const CPhysicsState& state,
                             float dt) const override;
  void PutTo(COutputStream& out) const override;

  void SetGroundCheckCallback(const ground_check& callback);
  void ClearGroundCheckCallback();
  void SetGroundReaction(EGroundReaction reaction);
  void SetImpactResponseCallback(const impact_response& callback);
  void ClearImpactResponseCallback();
  void SetMaximumPositiveVerticalVelocity(float velocity);

private:
  // Gives the time it took.
  float DoMovementStep(const CPhysicsWorld& world, CPhysicsSimulationObject& object, float dt,
                       bool stuck, bool first, CCollisionInfoList& list, TPhysicsObjectId& ground) const;
  bool IsAboveFloor(const CPhysicsWorld& world, const CPhysicsSimulationObject& object,
                    const CVector3f& position, const CTransform4f& xf) const;
  bool IsGoodCollision(const CPhysicsSimulationObject& object, const CCollisionContact& contact,
                       int impact, const CCollisionInfoList& list, const CVector3f& position) const;

  EGroundReaction mGroundReaction;
  float mMaxUpVelocity;
  TOptionalFunctor< ground_check > mGroundCheck;
  TOptionalFunctor< impact_response > mImpactResponse;
};
CHECK_SIZEOF(CPhysicsSteppedMoverColliderMP1, 0x58);
