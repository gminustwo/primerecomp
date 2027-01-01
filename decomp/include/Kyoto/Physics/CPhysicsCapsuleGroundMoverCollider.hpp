#pragma once

#include "Kyoto/Physics/IPhysicsMoverCollider.hpp"
#include "types.h"

class CCapsule;
class CCollisionInfoList;
class CInputStream;
class CPhysicsMotionState;
class CTransform4f;
class CVector3f;

// Walks like CPhysicsGroundMoverCollider, for an object that is a capsule: its round ends feel for the ground.
class CPhysicsCapsuleGroundMoverCollider : public IPhysicsMoverCollider {
public:
  // The last two are how much more it may be for each unit it moves.
  CPhysicsCapsuleGroundMoverCollider(float stepUp, float stepDown, float slopeUp, float slopeDown);
  CPhysicsCapsuleGroundMoverCollider(CInputStream& in);
  void MoveObject(const CPhysicsWorld& world, CPhysicsSimulationObject& object) const override;
  CAABox PredictMotionBounds(const CPhysicsWorld& world, const CPhysicsState& state,
                             float dt) const override;
  void PutTo(COutputStream& out) const override;

private:
  bool CanMoveUpAndDownFromPosition(const CPhysicsWorld& world,
                                    const CPhysicsSimulationObject& object,
                                    const CTransform4f& xf, CTransform4f* out) const;
  bool IsOnFloor(const CCollisionInfoList& list, const CPhysicsSimulationObject& object) const;
  // Both give the time it took.
  float MoveAlongGroundStepped(const CPhysicsWorld& world, CPhysicsSimulationObject& object,
                               const CCapsule& capsule, CCollisionInfoList& list, float dt,
                               CTransform4f& xf) const;
  float MoveAlongGroundSwept(const CPhysicsWorld& world, CPhysicsSimulationObject& object,
                             const CCapsule& capsule, CCollisionInfoList& list, float dt,
                             const CPhysicsMotionState& motion, CTransform4f& xf) const;
  void SnapToGround(const CPhysicsWorld& world, CPhysicsSimulationObject& object,
                    const CCapsule& capsule, const CTransform4f& xf,
                    const CPhysicsMotionState& motion, CCollisionInfoList& list) const;
  void CheckCollisionResults(const CPhysicsWorld& world, CPhysicsSimulationObject& object) const;
  float GetStepUpHeight(const CVector3f& move) const;
  // Between a floor and something above it: gives the way out along both.
  bool IsIntractableCollision(const CPhysicsWorld& world, const CPhysicsSimulationObject& object,
                              const CCollisionInfoList& list, const CVector3f& move,
                              CVector3f& along) const;
  float GetStepDownHeight(const CVector3f& move) const;
  bool IsOnWall(const CCollisionInfoList& list, const CPhysicsSimulationObject& object) const;

  float mStepUp;
  float mStepDown;
  float mSlopeUp;
  float mSlopeDown;
};
CHECK_SIZEOF(CPhysicsCapsuleGroundMoverCollider, 0x18);
