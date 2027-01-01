#pragma once

#include "Collision/CCollidableObject.hpp"
#include "types.h"

class CCollisionInfoList;
class CPhysicsSimulationObject;
class CPhysicsWorld;
class CTransform4f;
class CUnitVector3f;
class ICollisionFilter;
namespace NPhysicsTypes {
class CPhysicsNearList;
}

// What an object being simulated would touch elsewhere.
namespace NPhysicsSimulationUtils {

bool CheckCollision(const CPhysicsWorld& world, const CPhysicsSimulationObject& object, const CTransform4f& xf,
                    CCollisionInfoList& list);
bool CheckCollision(const CPhysicsWorld& world, const CPhysicsSimulationObject& object,
                    const CCollidableObject& collidable, const ICollisionFilter& filter, const CTransform4f& xf,
                    CCollisionInfoList& list);
bool CheckCollision_Boolean(const CPhysicsWorld& world, const CPhysicsSimulationObject& object,
                            const CTransform4f& xf);
bool CheckCollision_Boolean(const CPhysicsWorld& world, const CPhysicsSimulationObject& object,
                            const CTransform4f& xf, const ICollisionFilter& filter);
// These don't ask the object's own filter of results.
bool CheckCollision_Boolean_NoPostFilter(const CPhysicsWorld& world, const CPhysicsSimulationObject& object,
                                         const CTransform4f& xf);
bool CheckGlobalCollision_Boolean_NoPostFilter(const CPhysicsWorld& world, const CPhysicsSimulationObject& object,
                                               const CTransform4f& xf, const ICollisionFilter& filter);
// Moves the object in a direction, up to the distance, which becomes how far it got.
NCollisionRayCast::ERayResult CheckSweptCollision(const CPhysicsWorld& world,
                                                  const NPhysicsTypes::CPhysicsNearList& nearList,
                                                  const CPhysicsSimulationObject& object, const CTransform4f& xf,
                                                  const CUnitVector3f& direction, CCollisionInfoList& list,
                                                  float& distance);
NCollisionRayCast::ERayResult CheckSweptCollision(const CPhysicsWorld& world,
                                                  const NPhysicsTypes::CPhysicsNearList& nearList,
                                                  const CPhysicsSimulationObject& object,
                                                  const CCollidableObject& collidable, const CTransform4f& xf,
                                                  const CUnitVector3f& direction, CCollisionInfoList& list,
                                                  float& distance);

} // namespace NPhysicsSimulationUtils
