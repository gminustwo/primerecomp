#include "Collision/CCollisionPrimitiveMP1.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CTransform4f.hpp"

CCollisionPrimitiveMP1::CCollisionPrimitiveMP1() {}

CCollisionPrimitiveMP1::~CCollisionPrimitiveMP1() {}

CAABox CCollisionPrimitiveMP1::CalculateAABox(const CTransform4f& xf) const {
  return CAABox(xf.GetTranslation(), xf.GetTranslation());
}

CRayCastResultMP1 CCollisionPrimitiveMP1::CastRay(const CVector3f& start, const CVector3f& dir, float length,
                                                  const CTransform4f& xf) const {
  return CastRayInternal(start, dir, length, CMaterialFilterMP1::skPassEverything, xf);
}

CRayCastResultMP1 CCollisionPrimitiveMP1::CastRay(const CVector3f& start, const CVector3f& dir, float length,
                                                  const CMaterialFilterMP1& filter, const CTransform4f& xf) const {
  return CastRayInternal(start, dir, length, filter, xf);
}
