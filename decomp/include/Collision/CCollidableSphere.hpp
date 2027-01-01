#pragma once

#include "Collision/CCollidableObject.hpp"
#include "Kyoto/Math/CSphere.hpp"

class CCollidableAABox;
class CCollidableOBBox;

class CCollidableSphere : public CCollidableObject {
public:
  // 0: its center moves with the object but isn't turned or scaled. The names aren't known.
  enum ETransformationBehavior { kTB_Unknown0, kTB_Unknown1 };

  CCollidableSphere(const TUniqueId& scriptObjectId, const CCollisionMaterial& material, const CSphere& sphere,
                    ETransformationBehavior behavior);
  CCollidableSphere(CInputStream& in);
  CAABox GetTransformedAABox(const CTransform4f& xf) const override;
  CAABox GetAABox() const override;
  bool CanBoundsRotate() const override;
  EObjectType GetObjectType() const override;
  NCollisionRayCast::ERayResult RayCast(const CTransform4f& xf, const CFixedLengthRay& ray,
                                        const ICollisionFilter& filter, NCollisionRayCast::EBackfacingTris backfacing,
                                        float& distance, CUnitVector3f& normal,
                                        CCollisionMaterial& material) const override;
  CSphere GetTransformedSphere(const CTransform4f& xf) const;
  void SetSphere(const CSphere& sphere);
  inline const CSphere& GetSphere() const { return mSphere; }
  inline ETransformationBehavior GetBehavior() const { return mBehavior; }

  static bool Sphere_Sphere(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                            const CTransform4f& xfB, const ICollisionFilter& filter, CCollisionInfoList& list);
  static bool AABox_Sphere(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                           const CTransform4f& xfB, const ICollisionFilter& filter, CCollisionInfoList& list);
  static bool AABox_Sphere(const CCollidableAABox& a, const CTransform4f& xfA, const CCollidableSphere& b,
                           const CTransform4f& xfB, CCollisionInfoList& list);
  static bool Sphere_AABox(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                           const CTransform4f& xfB, const ICollisionFilter& filter, CCollisionInfoList& list);
  static bool OBBox_Sphere(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                           const CTransform4f& xfB, const ICollisionFilter& filter, CCollisionInfoList& list);
  static bool OBBox_Sphere(const CCollidableOBBox& a, const CTransform4f& xfA, const CCollidableSphere& b,
                           const CTransform4f& xfB, CCollisionInfoList& list);
  static bool Sphere_OBBox(const CCollidableObject& a, const CTransform4f& xfA, const CCollidableObject& b,
                           const CTransform4f& xfB, const ICollisionFilter& filter, CCollisionInfoList& list);

private:
  CSphere mSphere;
  ETransformationBehavior mBehavior;
  bool x38_; // set by SetSphere
};
CHECK_SIZEOF(CCollidableSphere, 0x40);
