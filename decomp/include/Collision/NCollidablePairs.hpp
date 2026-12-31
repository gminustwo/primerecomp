#pragma once

#include "Collision/CCollidableObject.hpp"

class CCollisionInfoList;
class CTransform4f;
class CUnitVector3f;
class ICollisionFilter;

// How each two kinds of objects meet: the first name is the first object's. The boolean ones only tell whether they
// do; the swept ones move the first object along a direction, at most as far as the distance says, and shorten it.
namespace NCollidablePairs {
bool AABox_OBBox(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                 const CTransform4f& xfB, const ICollisionFilter& filter, CCollisionInfoList& list);
bool Capsule_AABoxTree(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                       const CTransform4f& xfB, const ICollisionFilter& filter, CCollisionInfoList& list);
bool Capsule_OBBoxTree(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                       const CTransform4f& xfB, const ICollisionFilter& filter, CCollisionInfoList& list);
bool Capsule_AABox(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                   const CTransform4f& xfB, const ICollisionFilter& filter, CCollisionInfoList& list);
bool AABox_Capsule(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                   const CTransform4f& xfB, const ICollisionFilter& filter, CCollisionInfoList& list);
bool Capsule_OBBox(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                   const CTransform4f& xfB, const ICollisionFilter& filter, CCollisionInfoList& list);
bool Capsule_Sphere(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                    const CTransform4f& xfB, const ICollisionFilter& filter, CCollisionInfoList& list);
bool Sphere_Capsule(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                    const CTransform4f& xfB, const ICollisionFilter& filter, CCollisionInfoList& list);
bool Capsule_Capsule(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                     const CTransform4f& xfB, const ICollisionFilter& filter, CCollisionInfoList& list);
bool AABox_AABox_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                         const CTransform4f& xfB, const ICollisionFilter& filter);
bool AABox_Sphere_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                          const CTransform4f& xfB, const ICollisionFilter& filter);
bool AABox_OBBox_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                         const CTransform4f& xfB, const ICollisionFilter& filter);
bool AABox_AABoxTree_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                             const CTransform4f& xfB, const ICollisionFilter& filter);
bool AABox_OBBoxTree_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                             const CTransform4f& xfB, const ICollisionFilter& filter);
bool Sphere_AABox_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                          const CTransform4f& xfB, const ICollisionFilter& filter);
bool Sphere_Sphere_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                           const CTransform4f& xfB, const ICollisionFilter& filter);
bool Sphere_OBBox_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                          const CTransform4f& xfB, const ICollisionFilter& filter);
bool Sphere_AABoxTree_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                              const CTransform4f& xfB, const ICollisionFilter& filter);
bool OBBox_AABox_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                         const CTransform4f& xfB, const ICollisionFilter& filter);
bool OBBox_OBBox_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                         const CTransform4f& xfB, const ICollisionFilter& filter);
bool OBBox_Sphere_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                          const CTransform4f& xfB, const ICollisionFilter& filter);
bool OBBox_AABoxTree_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                             const CTransform4f& xfB, const ICollisionFilter& filter);
bool OBBox_OBBoxTree_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                             const CTransform4f& xfB, const ICollisionFilter& filter);
bool OBBox_Capsule_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                           const CTransform4f& xfB, const ICollisionFilter& filter);
bool Sphere_OBBoxTree_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                              const CTransform4f& xfB, const ICollisionFilter& filter);
bool Sphere_Capsule_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                            const CTransform4f& xfB, const ICollisionFilter& filter);
bool Capsule_AABox_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                           const CTransform4f& xfB, const ICollisionFilter& filter);
bool Capsule_OBBox_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                           const CTransform4f& xfB, const ICollisionFilter& filter);
bool Capsule_Sphere_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                            const CTransform4f& xfB, const ICollisionFilter& filter);
bool Capsule_Capsule_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                             const CTransform4f& xfB, const ICollisionFilter& filter);
bool Capsule_AABoxTree_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                               const CTransform4f& xfB, const ICollisionFilter& filter);
bool Capsule_OBBoxTree_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                               const CTransform4f& xfB, const ICollisionFilter& filter);
bool OBBoxTree_AABox_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                             const CTransform4f& xfB, const ICollisionFilter& filter);
bool OBBoxTree_Sphere_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                              const CTransform4f& xfB, const ICollisionFilter& filter);
bool OBBoxTree_OBBox_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                             const CTransform4f& xfB, const ICollisionFilter& filter);
bool OBBoxTree_Capsule_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                               const CTransform4f& xfB, const ICollisionFilter& filter);
NCollisionRayCast::ERayResult Sphere_AABoxTree_SweptBoolean(const CCollidableObject& a, const CTransform4f& xfA,
                                                            const CCollidableObject& b, const CTransform4f& xfB,
                                                            const ICollisionFilter& filter,
                                                            const CUnitVector3f& direction, float& distance);
NCollisionRayCast::ERayResult Sphere_OBBoxTree_SweptBoolean(const CCollidableObject& a, const CTransform4f& xfA,
                                                            const CCollidableObject& b, const CTransform4f& xfB,
                                                            const ICollisionFilter& filter,
                                                            const CUnitVector3f& direction, float& distance);
NCollisionRayCast::ERayResult Sphere_AABox_SweptBoolean(const CCollidableObject& a, const CTransform4f& xfA,
                                                        const CCollidableObject& b, const CTransform4f& xfB,
                                                        const ICollisionFilter& filter, const CUnitVector3f& direction,
                                                        float& distance);
NCollisionRayCast::ERayResult Sphere_Sphere_SweptBoolean(const CCollidableObject& a, const CTransform4f& xfA,
                                                         const CCollidableObject& b, const CTransform4f& xfB,
                                                         const ICollisionFilter& filter, const CUnitVector3f& direction,
                                                         float& distance);
NCollisionRayCast::ERayResult Sphere_Capsule_SweptBoolean(const CCollidableObject& a, const CTransform4f& xfA,
                                                          const CCollidableObject& b, const CTransform4f& xfB,
                                                          const ICollisionFilter& filter,
                                                          const CUnitVector3f& direction, float& distance);
NCollisionRayCast::ERayResult Sphere_AABoxTree_Swept(const CCollidableObject& a, const CTransform4f& xfA,
                                                     const CCollidableObject& b, const CTransform4f& xfB,
                                                     const ICollisionFilter& filter, const CUnitVector3f& direction,
                                                     CCollisionInfoList& list, float& distance);
NCollisionRayCast::ERayResult Sphere_OBBoxTree_Swept(const CCollidableObject& a, const CTransform4f& xfA,
                                                     const CCollidableObject& b, const CTransform4f& xfB,
                                                     const ICollisionFilter& filter, const CUnitVector3f& direction,
                                                     CCollisionInfoList& list, float& distance);
NCollisionRayCast::ERayResult Sphere_AABox_Swept(const CCollidableObject& a, const CTransform4f& xfA,
                                                 const CCollidableObject& b, const CTransform4f& xfB,
                                                 const ICollisionFilter& filter, const CUnitVector3f& direction,
                                                 CCollisionInfoList& list, float& distance);
NCollisionRayCast::ERayResult Sphere_Sphere_Swept(const CCollidableObject& a, const CTransform4f& xfA,
                                                  const CCollidableObject& b, const CTransform4f& xfB,
                                                  const ICollisionFilter& filter, const CUnitVector3f& direction,
                                                  CCollisionInfoList& list, float& distance);
NCollisionRayCast::ERayResult Sphere_OBBox_Swept(const CCollidableObject& a, const CTransform4f& xfA,
                                                 const CCollidableObject& b, const CTransform4f& xfB,
                                                 const ICollisionFilter& filter, const CUnitVector3f& direction,
                                                 CCollisionInfoList& list, float& distance);
NCollisionRayCast::ERayResult Sphere_Capsule_Swept(const CCollidableObject& a, const CTransform4f& xfA,
                                                   const CCollidableObject& b, const CTransform4f& xfB,
                                                   const ICollisionFilter& filter, const CUnitVector3f& direction,
                                                   CCollisionInfoList& list, float& distance);
} // namespace NCollidablePairs
