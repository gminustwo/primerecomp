#include "Collision/CCollidableSphereMP1.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/NCollisionRayCast.hpp"

CCollidableSphereMP1::CCollidableSphereMP1(const CSphere& sphere, const CMaterialListMP1& material)
: mSphere(sphere), mMaterial(material) {}

uint CCollidableSphereMP1::GetPrimType() const { return 'SPHR'; }

CRayCastResultMP1 CCollidableSphereMP1::CastRayInternal(const CVector3f& start, const CVector3f& dir, float length,
                                                        const CMaterialFilterMP1& filter, const CTransform4f& xf) const {
  if (!filter.Passes(mMaterial)) {
    return CRayCastResultMP1();
  }
  const CFixedLengthRay ray(start, CUnitVector3f(dir), length);
  float distance = ray.GetLength();
  CUnitVector3f normal = static_cast< const CUnitVector3f& >(CVector3f::skUpVector);
  CVector3f point = CVector3f::skZeroVector;
  const CSphere sphere(xf.GetTranslation() + mSphere.GetCenter(), mSphere.GetRadius());
  if (NCollisionRayCast::Sphere(ray, sphere, point, normal, distance) == NCollisionRayCast::kRR_Miss) {
    return CRayCastResultMP1();
  }
  const CVector3f hit = ray.GetStart() + distance * ray.GetDirection();
  return CRayCastResultMP1(distance, hit, CPlane(normal, CVector3f::Dot(hit, normal)), mMaterial);
}
