#pragma once

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Physics/CPhysicsNearList.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "types.h"

class CPhysicsWorld;

// The same object as the simulation sees it: a second state, copied over between updates.
class CPhysicsSimulationObject : public CPhysicsObject {
public:
  // The lists of the world's an object is in one of. Names are guesses.
  enum EList { kL_Objects, kL_NewObjects, kL_Max };
  struct SListLinks {
    inline SListLinks() : mPrev(nullptr), mNext(nullptr) {}

    CPhysicsSimulationObject* mPrev;
    CPhysicsSimulationObject* mNext;
  };

  CPhysicsSimulationObject(const rstl::ncrc_ptr< CCollidableObject >& collisionObject,
                           const CCollisionMaterial& material, NPhysicsTypes::EObjectType type,
                           const rstl::rc_ptr< IPhysicsMovementIntegrator >& integrator,
                           const rstl::rc_ptr< IPhysicsMoverCollider >& moverCollider,
                           const rstl::rc_ptr< ICollisionFilter >& filter,
                           const rstl::rc_ptr< IPhysicsCollisionResultFilter >& resultFilter,
                           float mass, const CVector3f& centerOfGravity,
                           const CVector3f& momentOfInertia, const CTransform4f& xf,
                           const TUniqueId& scriptObjectId, const TAreaId& area,
                           CPhysicsState::EObjectActivationState activationState);

  void PreSimulation();
  void RunSimulationStep(CPhysicsWorld& world);
  void PostSimulation();
  CAABox PredictMotionBoundsForSimulation(CPhysicsWorld& world);

  inline CPhysicsState& SimulationState() { return mSimulationState; }
  inline const CPhysicsState& GetSimulationState() const { return mSimulationState; }
  inline SListLinks& Links(EList list) { return mLinks[list]; }
  inline const SListLinks& GetLinks(EList list) const { return mLinks[list]; }
  inline NPhysicsTypes::CPhysicsNearList& NearList() { return mNearList; }
  inline const NPhysicsTypes::CPhysicsNearList& GetNearList() const { return mNearList; }
  inline const CAABox& GetPredictedBounds() const { return mPredictedBounds; }
  inline void SetPredictedBounds(const CAABox& box) { mPredictedBounds = box; }
  inline bool IsInIsland() const { return mInIsland; }
  inline void SetInIsland(bool inIsland) { mInIsland = inIsland; }

private:
  SListLinks mLinks[kL_Max];
  CPhysicsState mSimulationState;
  NPhysicsTypes::CPhysicsNearList mNearList;
  CAABox mPredictedBounds;
  bool mInIsland; // part of what is being simulated together
};
CHECK_SIZEOF(CPhysicsSimulationObject, 0x23c0);
