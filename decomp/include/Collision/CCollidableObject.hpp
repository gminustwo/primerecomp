#pragma once

#include "Collision/CCollisionMaterial.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "types.h"

class CAABox;
class CCollisionInfoList;
class CFixedLengthRay;
class CTransform4f;
class CUnitVector3f;
class ICollisionFilter;

typedef CValueVersionId< uint, ushort, ushort, 16, 16 > TPhysicsObjectId;
extern const TPhysicsObjectId kInvalidPhysicsObjectId;

namespace NCollisionRayCast {
enum EBackfacingTris { kBT_Unknown0, kBT_Unknown1 };
enum ERayResult { kRR_Miss, kRR_Inside, kRR_Hit }; // the values' names are guesses
} // namespace NCollisionRayCast

// A shape objects collide with, the GameCube game's CCollisionPrimitive.
class CCollidableObject {
public:
  // The names are guesses.
  enum EObjectType { kOT_AABox, kOT_Sphere, kOT_OBBox, kOT_AABoxTree, kOT_OBBoxTree, kOT_Capsule };

  CCollidableObject(const TUniqueId& scriptObjectId, const CCollisionMaterial& material);
  CCollidableObject(CInputStream& in);
  virtual ~CCollidableObject() = 0;
  virtual CAABox GetTransformedAABox(const CTransform4f& xf) const = 0;
  virtual CAABox GetAABox() const = 0;
  virtual bool CanBoundsRotate() const = 0;
  virtual EObjectType GetObjectType() const = 0;
  virtual NCollisionRayCast::ERayResult RayCast(const CTransform4f& xf, const CFixedLengthRay& ray,
                                                const ICollisionFilter& filter,
                                                NCollisionRayCast::EBackfacingTris backfacing, float& distance,
                                                CUnitVector3f& normal, CCollisionMaterial& material) const = 0;

  // How two objects meet, by a function for each pair of types. The swept ones move the first along a direction as far
  // as the distance and shorten that.
  static bool GetCollision(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                           const CTransform4f& xfB, const ICollisionFilter& filter, CCollisionInfoList& list);
  static bool GetCollision_Boolean(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                                   const CTransform4f& xfB, const ICollisionFilter& filter);
  static NCollisionRayCast::ERayResult GetSweptCollision(const CCollidableObject& a, const CTransform4f& xfA,
                                                         const CCollidableObject& b, const CTransform4f& xfB,
                                                         const ICollisionFilter& filter,
                                                         const CUnitVector3f& direction, CCollisionInfoList& list,
                                                         float& distance);
  static NCollisionRayCast::ERayResult GetSweptCollision_Boolean(const CCollidableObject& a, const CTransform4f& xfA,
                                                                 const CCollidableObject& b, const CTransform4f& xfB,
                                                                 const ICollisionFilter& filter,
                                                                 const CUnitVector3f& direction, float& distance);

  inline const CCollisionMaterial& GetMaterial() const { return mMaterial; }
  inline void SetMaterial(const CCollisionMaterial& material) { mMaterial = material; }
  inline TUniqueId GetScriptObjectId() const { return mScriptObjectId; }
  inline void SetScriptObjectId(TUniqueId id) { mScriptObjectId = id; }
  inline TPhysicsObjectId GetPhysicsObjectId() const { return mPhysicsObjectId; }
  inline void SetPhysicsObjectId(TPhysicsObjectId id) { mPhysicsObjectId = id; }

private:
  TPhysicsObjectId mPhysicsObjectId;
  TUniqueId mScriptObjectId;

protected:
  CCollisionMaterial mMaterial;
};
inline CCollidableObject::~CCollidableObject() {}
CHECK_SIZEOF(CCollidableObject, 0x28);
