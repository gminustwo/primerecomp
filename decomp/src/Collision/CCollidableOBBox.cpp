#include "Collision/CCollidableOBBox.hpp"

#include "Collision/ICollisionFilter.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/NCollisionRayCast.hpp"

CCollidableOBBox::CCollidableOBBox(const TUniqueId& scriptObjectId, const CCollisionMaterial& material,
                                   const COBBox& box)
: CCollidableObject(scriptObjectId, material), mBox(box) {}

CCollidableOBBox::CCollidableOBBox(CInputStream& in) : CCollidableObject(in), mBox(in) {}

CAABox CCollidableOBBox::GetTransformedAABox(const CTransform4f& xf) const { return mBox.CalculateAABox(xf); }

CAABox CCollidableOBBox::GetAABox() const { return mBox.CalculateAABox(); }

bool CCollidableOBBox::CanBoundsRotate() const { return true; }

CCollidableObject::EObjectType CCollidableOBBox::GetObjectType() const { return kOT_OBBox; }

NCollisionRayCast::ERayResult CCollidableOBBox::RayCast(
    const CTransform4f& xf, const CFixedLengthRay& ray, const ICollisionFilter& filter,
    NCollisionRayCast::EBackfacingTris backfacing, float& distance, CUnitVector3f& normal,
    CCollisionMaterial& material) const {
  if (!filter.Passes(*this, mMaterial)) {
    return NCollisionRayCast::kRR_Miss;
  }
  float hitDistance = ray.GetLength();
  CUnitVector3f hitNormal(0.f, 1.f, 0.f);
  CVector3f hitPoint(0.f, 0.f, 0.f);
  const NCollisionRayCast::ERayResult result =
      NCollisionRayCast::OBBox(ray, GetTransformedOBBox(xf), hitPoint, hitNormal, hitDistance);
  if (result != NCollisionRayCast::kRR_Miss) {
    distance = hitDistance;
    material = mMaterial;
    normal = hitNormal;
  }
  return result;
}
