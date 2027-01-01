#pragma once

#include "Collision/CCollidableObject.hpp"
#include "Collision/CCollisionMaterial.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Physics/NPhysicsTypes.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "rstl/optional_object.hpp"

class CAABox;
class CCollisionInfoList;
class CFixedLengthRay;
class CPhysicsObject;
class CPhysicsWorld;
class CSphere;
class CTransform4f;
class CUnitVector3f;
class ICollisionFilter;
namespace NPhysicsTypes {
class CPhysicsNearList;
}

// Questions to the physics world: what is near, what a ray meets, what a shape touches or meets on its way. filter
// says which surfaces count; materialFilter which objects are looked at, by the material of the whole object.
namespace NPhysicsCollision {
// What a ray met first.
struct SRayResult {
  NCollisionRayCast::ERayResult x0_ = NCollisionRayCast::kRR_Miss; // 0 when nothing
  TUniqueId mScriptObjectId = kInvalidUniqueId;                    // the names are guesses
  TPhysicsObjectId mObjectId = kInvalidPhysicsObjectId;
  float mDistance = 0.f;
  CVector3f mNormal = CVector3f::skUpVector;
  CCollisionMaterial mMaterial = CCollisionMaterial::DefaultCollisionMaterial();
};
CHECK_SIZEOF(SRayResult, 0x30);

// These make a list of what may touch the box or the ray, except self.
void FindOverlap(const CPhysicsWorld& world, const CAABox& box, const TPhysicsObjectId& self,
                 NPhysicsTypes::CPhysicsNearList& nearList);
void FindOverlap(const CPhysicsWorld& world, const CFixedLengthRay& ray, const TPhysicsObjectId& self,
                 NPhysicsTypes::CPhysicsNearList& nearList);
void FindOverlap(const CPhysicsWorld& world, const CAABox& box, const TPhysicsObjectId& self,
                 const ICollisionFilter& materialFilter, NPhysicsTypes::CPhysicsNearList& nearList);
void FindOverlap(const CPhysicsWorld& world, const CFixedLengthRay& ray, const TPhysicsObjectId& self,
                 const ICollisionFilter& materialFilter, NPhysicsTypes::CPhysicsNearList& nearList);

// The closest thing the ray meets; ignored is left out.
NCollisionRayCast::ERayResult RayIntersection(const CPhysicsWorld& world, const CFixedLengthRay& ray,
                                              const ICollisionFilter& filter, const TPhysicsObjectId& ignored,
                                              SRayResult& result);
NCollisionRayCast::ERayResult RayIntersection(const CPhysicsWorld& world, const CFixedLengthRay& ray,
                                              const ICollisionFilter& filter, const TPhysicsObjectId& ignored,
                                              NCollisionRayCast::EBackfacingTris backfacing, SRayResult& result);
NCollisionRayCast::ERayResult RayIntersection(const CPhysicsWorld& world,
                                              const NPhysicsTypes::CPhysicsNearList& nearList,
                                              const CFixedLengthRay& ray, const ICollisionFilter& filter,
                                              NCollisionRayCast::EBackfacingTris backfacing, SRayResult& result);
NCollisionRayCast::ERayResult RayIntersection(const CPhysicsWorld& world, const CFixedLengthRay& ray,
                                              const ICollisionFilter& filter, SRayResult& result);
NCollisionRayCast::ERayResult RayIntersection(const CPhysicsWorld& world, const CFixedLengthRay& ray,
                                              const ICollisionFilter& filter,
                                              NCollisionRayCast::EBackfacingTris backfacing, SRayResult& result);
NCollisionRayCast::ERayResult RayIntersection(const CPhysicsWorld& world,
                                              const NPhysicsTypes::CPhysicsNearList& nearList,
                                              const CFixedLengthRay& ray, const ICollisionFilter& filter,
                                              SRayResult& result);
// Not 0 when something is in the way; ignored is left out.
NCollisionRayCast::ERayResult RayIntersection_Boolean(const CPhysicsWorld& world, const CFixedLengthRay& ray,
                                                      const ICollisionFilter& filter,
                                                      const TPhysicsObjectId& ignored);
NCollisionRayCast::ERayResult RayIntersection_Boolean(const CPhysicsWorld& world,
                                                      const NPhysicsTypes::CPhysicsNearList& nearList,
                                                      const CFixedLengthRay& ray, const ICollisionFilter& filter);
NCollisionRayCast::ERayResult RayIntersection_Boolean(const CPhysicsWorld& world,
                                                      const NPhysicsTypes::CPhysicsNearList& nearList,
                                                      const CFixedLengthRay& ray, const ICollisionFilter& filter,
                                                      NCollisionRayCast::EBackfacingTris backfacing);

// Whether the object or the box would touch one of the near list there; with what goes into the list.
bool GetCollision(const CPhysicsWorld& world, const CCollidableObject& object, const CTransform4f& xf,
                  const NPhysicsTypes::CPhysicsNearList& nearList, const ICollisionFilter& filter,
                  CCollisionInfoList& list);
bool GetCollision(const CPhysicsWorld& world, const CAABox& box, const NPhysicsTypes::CPhysicsNearList& nearList,
                  const ICollisionFilter& filter, CCollisionInfoList& list);
// Whether the object would touch something there; with what goes into the list.
bool GetCollisionWithWorld(const CPhysicsWorld& world, TPhysicsObjectId id, const ICollisionFilter& filter,
                           CCollisionInfoList& list);
bool GetCollisionWithWorld(const CPhysicsWorld& world, TPhysicsObjectId id, const ICollisionFilter& filter,
                           const ICollisionFilter& materialFilter, CCollisionInfoList& list);
bool GetCollisionWithWorld(const CPhysicsWorld& world, TPhysicsObjectId id, const CTransform4f& xf,
                           const ICollisionFilter& filter, CCollisionInfoList& list);
bool GetCollisionWithWorld(const CPhysicsWorld& world, TPhysicsObjectId id, const CTransform4f& xf,
                           const ICollisionFilter& filter, const ICollisionFilter& materialFilter,
                           CCollisionInfoList& list);
bool GetCollisionWithWorld(const CPhysicsWorld& world, const CAABox& box, const ICollisionFilter& filter,
                           CCollisionInfoList& list);
bool GetCollisionWithWorld(const CPhysicsWorld& world, const CCollidableObject& object, const CTransform4f& xf,
                           const ICollisionFilter& filter, CCollisionInfoList& list);
bool GetCollisionWithWorld(const CPhysicsWorld& world, const CCollidableObject& object, const CTransform4f& xf,
                           const ICollisionFilter& filter, const ICollisionFilter& materialFilter,
                           const TPhysicsObjectId& ignored, CCollisionInfoList& list);
bool GetCollisionWithWorld(const CPhysicsWorld& world, const CCollidableObject& object, const CTransform4f& xf,
                           const ICollisionFilter& filter, const ICollisionFilter& materialFilter,
                           CCollisionInfoList& list);

// How far to move the object so that it touches nothing: tries directions at growing distances below maxDistance.
rstl::optional_object< CVector3f > CalculateOffsetToSafeCollisionPoint(const CPhysicsWorld& world,
                                                                       const CPhysicsObject& object,
                                                                       const CTransform4f& xf, float maxDistance);
rstl::optional_object< CVector3f > CalculateOffsetToSafeCollisionPoint(const CPhysicsWorld& world,
                                                                       TPhysicsObjectId id,
                                                                       const CCollidableObject& object,
                                                                       const CTransform4f& xf,
                                                                       const ICollisionFilter& filter,
                                                                       float maxDistance);
rstl::optional_object< CVector3f > CalculateOffsetToSafeCollisionPointWithUpAsLastResort(const CPhysicsWorld& world,
                                                                                         const CPhysicsObject& object,
                                                                                         const CTransform4f& xf,
                                                                                         float maxDistance);
rstl::optional_object< CVector3f >
CalculateOffsetToSafeCollisionPointWithUpAsLastResort(const CPhysicsWorld& world, TPhysicsObjectId id,
                                                      const CCollidableObject& object, const CTransform4f& xf,
                                                      const ICollisionFilter& filter, float maxDistance);

// Whether the object would touch one of the list there.
bool GetCollision_Boolean(const CPhysicsWorld& world, const CCollidableObject& object, const CTransform4f& xf,
                          const NPhysicsTypes::CPhysicsNearList& nearList, const ICollisionFilter& filter);
bool GetCollisionWithWorld_Boolean(const CPhysicsWorld& world, const CCollidableObject& object,
                                   const CTransform4f& xf, const ICollisionFilter& filter);
bool GetCollisionWithWorld_Boolean(const CPhysicsWorld& world, const CCollidableObject& object,
                                   const CTransform4f& xf, const ICollisionFilter& filter,
                                   const ICollisionFilter& materialFilter);
bool GetCollisionWithWorld_Boolean(const CPhysicsWorld& world, const CAABox& box, const ICollisionFilter& filter);
bool GetCollisionWithWorld_Boolean(const CPhysicsWorld& world, const CSphere& sphere,
                                   const ICollisionFilter& filter);
bool GetCollision_Boolean(const CCollidableObject& object, const CTransform4f& xf, const CPhysicsObject& other,
                          const ICollisionFilter& filter);
bool GetCollision_Boolean(const CAABox& box, const CPhysicsObject& other, const ICollisionFilter& filter);

// Whether something is in the way of the object or the sphere, up to the distance, which becomes how far it got.
bool GetSweptCollision_Boolean(const CPhysicsWorld& world, const CCollidableObject& object, const CTransform4f& xf,
                               const NPhysicsTypes::CPhysicsNearList& nearList, const ICollisionFilter& filter,
                               const CUnitVector3f& direction, float& distance);
bool GetSweptCollision_Boolean(const CPhysicsWorld& world, const CCollidableObject& object, const CTransform4f& xf,
                               const ICollisionFilter& filter, const ICollisionFilter& materialFilter,
                               const TPhysicsObjectId& ignored, const CUnitVector3f& direction, float& distance);
bool GetSweptCollision_Boolean(const CPhysicsWorld& world, const CSphere& sphere, const ICollisionFilter& filter,
                               const ICollisionFilter& materialFilter, const CUnitVector3f& direction,
                               float& distance);
bool GetSweptCollision_Boolean(const CPhysicsWorld& world, TPhysicsObjectId id,
                               const ICollisionFilter& materialFilter, const CUnitVector3f& direction,
                               float& distance);
// The same with what is met, where the simulation has the objects now.
NCollisionRayCast::ERayResult GetSweptCollision(const CPhysicsWorld& world, const CCollidableObject& object,
                                                const CTransform4f& xf,
                                                const NPhysicsTypes::CPhysicsNearList& nearList,
                                                const ICollisionFilter& filter, const CUnitVector3f& direction,
                                                float& distance, CCollisionInfoList& list);
NCollisionRayCast::ERayResult GetSweptCollision(const CPhysicsWorld& world, const CCollidableObject& object,
                                                const CTransform4f& xf, const ICollisionFilter& filter,
                                                const ICollisionFilter& materialFilter,
                                                const CUnitVector3f& direction, float& distance,
                                                CCollisionInfoList& list);
NCollisionRayCast::ERayResult GetSweptCollision(const CPhysicsWorld& world, const CCollidableObject& object,
                                                const CTransform4f& xf, const ICollisionFilter& filter,
                                                const ICollisionFilter& materialFilter,
                                                const TPhysicsObjectId& ignored, const CUnitVector3f& direction,
                                                float& distance, CCollisionInfoList& list);
NCollisionRayCast::ERayResult GetSweptCollision(const CPhysicsWorld& world, const CSphere& sphere,
                                                const ICollisionFilter& filter,
                                                const ICollisionFilter& materialFilter,
                                                const TPhysicsObjectId& ignored, const CUnitVector3f& direction,
                                                float& distance, CCollisionInfoList& list);
NCollisionRayCast::ERayResult GetSweptCollision(const CPhysicsWorld& world, const CSphere& sphere,
                                                const ICollisionFilter& filter,
                                                const ICollisionFilter& materialFilter,
                                                const CUnitVector3f& direction, float& distance,
                                                CCollisionInfoList& list);
NCollisionRayCast::ERayResult GetSweptCollision(const CPhysicsWorld& world, const CSphere& sphere,
                                                const ICollisionFilter& filter, const CUnitVector3f& direction,
                                                float& distance, CCollisionInfoList& list);
} // namespace NPhysicsCollision
