#include "Collision/CCollidableCapsule.hpp"

#include "Collision/ICollisionFilter.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/NCollisionRayCast.hpp"
#include "Kyoto/Streams/CInputStream.hpp"

CCollidableCapsule::CCollidableCapsule(const TUniqueId& scriptObjectId, const CCollisionMaterial& material,
                                       const CCapsule& capsule, ETransformType transform)
: CCollidableObject(scriptObjectId, material), mCapsule(capsule), mTransformType(transform), x44_(false) {}

CCollidableCapsule::CCollidableCapsule(CInputStream& in)
: CCollidableObject(in), mCapsule(in), mTransformType(static_cast< ETransformType >(static_cast< signed char >(in.ReadInt8()))), x44_(false) {}

CAABox CCollidableCapsule::GetTransformedAABox(const CTransform4f& xf) const {
  if (mTransformType == kTT_Unknown1) {
    return mCapsule.CalculateAABox().GetTranslatedAABox(xf.GetColumn(3));
  }
  return mCapsule.CalculateAABox(xf);
}

CAABox CCollidableCapsule::GetAABox() const { return mCapsule.CalculateAABox(); }

bool CCollidableCapsule::CanBoundsRotate() const { return mTransformType != kTT_Unknown1; }

CCollidableObject::EObjectType CCollidableCapsule::GetObjectType() const { return kOT_Capsule; }

NCollisionRayCast::ERayResult CCollidableCapsule::RayCast(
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
      NCollisionRayCast::Capsule(ray, GetTransformedCapsule(xf), hitPoint, hitNormal, hitDistance);
  if (result != NCollisionRayCast::kRR_Miss) {
    distance = hitDistance;
    material = mMaterial;
    normal = hitNormal;
  }
  return result;
}

CCapsule CCollidableCapsule::GetTransformedCapsule(const CTransform4f& xf) const {
  if (mTransformType == kTT_Unknown1) {
    return mCapsule.GetTranslatedCapsule(xf.GetColumn(3));
  }
  return mCapsule.GetTransformedCapsule(xf);
}

const CCapsule& CCollidableCapsule::GetCapsule() const { return mCapsule; }

void CCollidableCapsule::SetCapsule(const CCapsule& capsule) {
  mCapsule = capsule;
  x44_ = true;
}
