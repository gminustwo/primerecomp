#include "Collision/CCollidableAABoxMP1.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/NCollisionRayCast.hpp"

CCollidableAABoxMP1::CCollidableAABoxMP1(const CAABox& box, const CMaterialListMP1& material)
: mBox(box), mMaterial(material) {}

uint CCollidableAABoxMP1::GetPrimType() const { return 'AABX'; }

CRayCastResultMP1 CCollidableAABoxMP1::CastRayInternal(const CVector3f& start, const CVector3f& dir, float length,
                                                       const CMaterialFilterMP1& filter, const CTransform4f& xf) const {
  if (!filter.Passes(mMaterial)) {
    return CRayCastResultMP1();
  }
  const CFixedLengthRay ray(start, CUnitVector3f(dir), length);
  float distance = ray.GetLength();
  CUnitVector3f normal = static_cast< const CUnitVector3f& >(CVector3f::skUpVector);
  if (NCollisionRayCast::AABox(ray, mBox.GetTransformedAABox(xf), normal, distance) == NCollisionRayCast::kRR_Miss) {
    return CRayCastResultMP1();
  }
  const CVector3f hit = ray.GetStart() + distance * ray.GetDirection();
  return CRayCastResultMP1(distance, hit, CPlane(normal, CVector3f::Dot(hit, normal)), mMaterial);
}
