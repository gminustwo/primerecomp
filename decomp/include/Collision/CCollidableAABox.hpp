#pragma once

#include "Collision/CCollidableObject.hpp"
#include "Kyoto/Math/CAABox.hpp"

// A box that moves with its object but never turns.
class CCollidableAABox : public CCollidableObject {
public:
  CCollidableAABox(const TUniqueId& scriptObjectId, const CCollisionMaterial& material,
                   const CAABox& box);
  CCollidableAABox(CInputStream& in);
  CAABox GetTransformedAABox(const CTransform4f& xf) const override;
  CAABox GetAABox() const override;
  bool CanBoundsRotate() const override;
  EObjectType GetObjectType() const override;
  NCollisionRayCast::ERayResult RayCast(const CTransform4f& xf, const CFixedLengthRay& ray,
                                        const ICollisionFilter& filter, NCollisionRayCast::EBackfacingTris backfacing,
                                        float& distance, CUnitVector3f& normal,
                                        CCollisionMaterial& material) const override;

  static bool AABox_AABox(const CCollidableObject& a, const CTransform4f& xfA,
                          const CCollidableObject& b, const CTransform4f& xfB,
                          const ICollisionFilter& filter, CCollisionInfoList& list);

private:
  CAABox mBox;
};
CHECK_SIZEOF(CCollidableAABox, 0x40);
