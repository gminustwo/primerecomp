#pragma once

#include "Kyoto/Physics/IPhysicsMoverCollider.hpp"
#include "Kyoto/Physics/IPhysicsMovementIntegrator.hpp"
#include "types.h"

class CCollisionInfoList;
class CInputStream;
class CPhysicsMotionState;
class CTransform4f;
class CVector3f;

// Walks: keeps the object on the ground and takes it up and down steps.
class CPhysicsGroundMoverCollider : public IPhysicsMoverCollider {
public:
  // The last two are how much more it may be for each unit it moves: the actors give 0.
  CPhysicsGroundMoverCollider(float stepUp, float stepDown, float slopeUp, float slopeDown, bool e);
  CPhysicsGroundMoverCollider(CInputStream& in);
  void MoveObject(const CPhysicsWorld& world, CPhysicsSimulationObject& object) const override;
  CAABox PredictMotionBounds(const CPhysicsWorld& world, const CPhysicsState& state,
                             float dt) const override;
  void PutTo(COutputStream& out) const override;

private:
  bool CanMoveUpAndDownFromPosition(const CPhysicsWorld& world,
                                    const CPhysicsSimulationObject& object,
                                    const CCollisionInfoList& list, const CTransform4f& xf,
                                    CTransform4f* out) const;
  // Gives the time it took.
  float MoveAlongGround(const CPhysicsWorld& world, CPhysicsSimulationObject& object,
                        CCollisionInfoList& list, float dt,
                        IPhysicsMovementIntegrator::EApplyExtraMotion& extra,
                        CTransform4f& xf) const;
  void SnapToGround(const CPhysicsWorld& world, CPhysicsSimulationObject& object,
                    const CTransform4f& xf, const CPhysicsMotionState& motion,
                    CCollisionInfoList& list) const;
  void CheckCollisionResults(const CPhysicsWorld& world, CPhysicsSimulationObject& object) const;
  float GetStepUpHeight(const CVector3f& move) const;
  float GetStepDownHeight(const CVector3f& move) const;
  bool IsOnWallAtPosition(const CPhysicsWorld& world, const CPhysicsSimulationObject& object,
                          const CTransform4f& xf, CCollisionInfoList& list) const;

  float mStepUp;
  float mStepDown;
  float mSlopeUp;
  float mSlopeDown;
  bool x18_;
};
CHECK_SIZEOF(CPhysicsGroundMoverCollider, 0x20);
