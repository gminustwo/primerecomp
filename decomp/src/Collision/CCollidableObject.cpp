#include "Collision/CCollidableObject.hpp"

#include "Collision/CCollidableAABox.hpp"
#include "Collision/CCollidableAABoxTree.hpp"
#include "Collision/CCollidableOBBoxTree.hpp"
#include "Collision/CCollidableSphere.hpp"
#include "Collision/CCollisionInfoList.hpp"
#include "Collision/ICollisionFilter.hpp"
#include "Collision/NCollidablePairs.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Streams/CInputStream.hpp"

CCollidableObject::CCollidableObject(const TUniqueId& scriptObjectId,
                                     const CCollisionMaterial& material)
: mPhysicsObjectId(kInvalidPhysicsObjectId)
, mScriptObjectId(scriptObjectId)
, mMaterial(material) {}

CCollidableObject::CCollidableObject(CInputStream& in)
: mPhysicsObjectId(in.ReadUint32()), mScriptObjectId(in.ReadUint32()), mMaterial(in) {}

// By the types of the first and the second object; the names are guesses.
static const int kObjectTypeCount = 6;

typedef bool (*FCollision)(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                           const CTransform4f& xfB, const ICollisionFilter& filter, CCollisionInfoList& list);
typedef bool (*FBooleanCollision)(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                                  const CTransform4f& xfB, const ICollisionFilter& filter);
typedef NCollisionRayCast::ERayResult (*FSweptCollision)(const CCollidableObject& a, const CTransform4f& xfA,
                                                         const CCollidableObject& b, const CTransform4f& xfB,
                                                         const ICollisionFilter& filter,
                                                         const CUnitVector3f& direction, CCollisionInfoList& list,
                                                         float& distance);
typedef NCollisionRayCast::ERayResult (*FSweptBooleanCollision)(const CCollidableObject& a, const CTransform4f& xfA,
                                                                const CCollidableObject& b, const CTransform4f& xfB,
                                                                const ICollisionFilter& filter,
                                                                const CUnitVector3f& direction, float& distance);

static const FCollision kCollisions[kObjectTypeCount][kObjectTypeCount] = {
    {CCollidableAABox::AABox_AABox, CCollidableSphere::AABox_Sphere, NCollidablePairs::AABox_OBBox,
     CCollidableAABoxTree::AABox_AABoxTree, CCollidableOBBoxTree::AABox_OBBoxTree, NCollidablePairs::AABox_Capsule},
    {CCollidableSphere::Sphere_AABox, CCollidableSphere::Sphere_Sphere, CCollidableSphere::Sphere_OBBox,
     CCollidableAABoxTree::Sphere_AABoxTree, CCollidableOBBoxTree::Sphere_OBBoxTree,
     NCollidablePairs::Sphere_Capsule},
    {},
    {},
    {},
    {NCollidablePairs::Capsule_AABox, NCollidablePairs::Capsule_Sphere, NCollidablePairs::Capsule_OBBox,
     NCollidablePairs::Capsule_AABoxTree, NCollidablePairs::Capsule_OBBoxTree, NCollidablePairs::Capsule_Capsule},
};

static const FBooleanCollision kBooleanCollisions[kObjectTypeCount][kObjectTypeCount] = {
    {NCollidablePairs::AABox_AABox_Boolean, NCollidablePairs::AABox_Sphere_Boolean,
     NCollidablePairs::AABox_OBBox_Boolean, NCollidablePairs::AABox_AABoxTree_Boolean,
     NCollidablePairs::AABox_OBBoxTree_Boolean, nullptr},
    {NCollidablePairs::Sphere_AABox_Boolean, NCollidablePairs::Sphere_Sphere_Boolean,
     NCollidablePairs::Sphere_OBBox_Boolean, NCollidablePairs::Sphere_AABoxTree_Boolean,
     NCollidablePairs::Sphere_OBBoxTree_Boolean, NCollidablePairs::Sphere_Capsule_Boolean},
    {NCollidablePairs::OBBox_AABox_Boolean, NCollidablePairs::OBBox_Sphere_Boolean,
     NCollidablePairs::OBBox_OBBox_Boolean, NCollidablePairs::OBBox_AABoxTree_Boolean,
     NCollidablePairs::OBBox_OBBoxTree_Boolean, NCollidablePairs::OBBox_Capsule_Boolean},
    {},
    {NCollidablePairs::OBBoxTree_AABox_Boolean, NCollidablePairs::OBBoxTree_Sphere_Boolean,
     NCollidablePairs::OBBoxTree_OBBox_Boolean, nullptr, nullptr, NCollidablePairs::OBBoxTree_Capsule_Boolean},
    {NCollidablePairs::Capsule_AABox_Boolean, NCollidablePairs::Capsule_Sphere_Boolean,
     NCollidablePairs::Capsule_OBBox_Boolean, NCollidablePairs::Capsule_AABoxTree_Boolean,
     NCollidablePairs::Capsule_OBBoxTree_Boolean, NCollidablePairs::Capsule_Capsule_Boolean},
};

static const FSweptCollision kSweptCollisions[kObjectTypeCount][kObjectTypeCount] = {
    {},
    {NCollidablePairs::Sphere_AABox_Swept, NCollidablePairs::Sphere_Sphere_Swept,
     NCollidablePairs::Sphere_OBBox_Swept, NCollidablePairs::Sphere_AABoxTree_Swept,
     NCollidablePairs::Sphere_OBBoxTree_Swept, NCollidablePairs::Sphere_Capsule_Swept},
};

static const FSweptBooleanCollision kSweptBooleanCollisions[kObjectTypeCount][kObjectTypeCount] = {
    {},
    {NCollidablePairs::Sphere_AABox_SweptBoolean, NCollidablePairs::Sphere_Sphere_SweptBoolean, nullptr,
     NCollidablePairs::Sphere_AABoxTree_SweptBoolean, NCollidablePairs::Sphere_OBBoxTree_SweptBoolean,
     NCollidablePairs::Sphere_Capsule_SweptBoolean},
};

bool CCollidableObject::GetCollision(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                                     const CTransform4f& xfB, const ICollisionFilter& filter,
                                     CCollisionInfoList& list) {
  const EObjectType typeB = b.GetObjectType();
  const FCollision collision = kCollisions[a.GetObjectType()][typeB];
  return collision != nullptr ? collision(a, xfA, b, xfB, filter, list) : false;
}

bool CCollidableObject::GetCollision_Boolean(const CCollidableObject& a, const CTransform4f& xfA,
                                             const CCollidableObject& b, const CTransform4f& xfB,
                                             const ICollisionFilter& filter) {
  const EObjectType typeB = b.GetObjectType();
  const FBooleanCollision collision = kBooleanCollisions[a.GetObjectType()][typeB];
  return collision != nullptr ? collision(a, xfA, b, xfB, filter) : false;
}

NCollisionRayCast::ERayResult
CCollidableObject::GetSweptCollision(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                                     const CTransform4f& xfB, const ICollisionFilter& filter,
                                     const CUnitVector3f& direction, CCollisionInfoList& list, float& distance) {
  const EObjectType typeB = b.GetObjectType();
  const FSweptCollision collision = kSweptCollisions[a.GetObjectType()][typeB];
  return collision != nullptr ? collision(a, xfA, b, xfB, filter, direction, list, distance)
                              : NCollisionRayCast::kRR_Miss;
}

NCollisionRayCast::ERayResult
CCollidableObject::GetSweptCollision_Boolean(const CCollidableObject& a, const CTransform4f& xfA,
                                             const CCollidableObject& b, const CTransform4f& xfB,
                                             const ICollisionFilter& filter, const CUnitVector3f& direction,
                                             float& distance) {
  const EObjectType typeB = b.GetObjectType();
  const FSweptBooleanCollision collision = kSweptBooleanCollisions[a.GetObjectType()][typeB];
  return collision != nullptr ? collision(a, xfA, b, xfB, filter, direction, distance) : NCollisionRayCast::kRR_Miss;
}
