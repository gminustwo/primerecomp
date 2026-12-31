#pragma once

#include "Collision/CCollidableObject.hpp"
#include "Collision/COBBox.hpp"

// A box that turns with its object.
class CCollidableOBBox : public CCollidableObject {
public:
  CCollidableOBBox(const TUniqueId& scriptObjectId, const CCollisionMaterial& material, const COBBox& box);
  CCollidableOBBox(CInputStream& in);
  CAABox GetTransformedAABox(const CTransform4f& xf) const override;
  CAABox GetAABox() const override;
  bool CanBoundsRotate() const override;
  EObjectType GetObjectType() const override;
  NCollisionRayCast::ERayResult RayCast(const CTransform4f& xf, const CFixedLengthRay& ray,
                                        const ICollisionFilter& filter, NCollisionRayCast::EBackfacingTris backfacing,
                                        float& distance, CUnitVector3f& normal,
                                        CCollisionMaterial& material) const override;

  // The names are guesses: always inlined.
  inline const COBBox& GetOBBox() const { return mBox; }
  inline COBBox GetTransformedOBBox(const CTransform4f& xf) const { return COBBox(mBox, xf); }

private:
  COBBox mBox;
};
CHECK_SIZEOF(CCollidableOBBox, 0x60);
